/*******************************************************************************
 * Omnibox / Upper Echelon (Titan)
 * Tier 2: Parallel DAG Service Supervisor & Control CLI (Pure C++20)
 *
 * - Filename:    omni_titan.cc
 * - Layer Tier:  Tier 2 (High-Level Heavy Lifters)
 * - Language:    C++20 (-fno-exceptions -fno-rtti, zero <iostream>)
 * - Description: Parses *.svc files in /etc/echelon/services/, resolves parallel DAG,
 *                supervises processes via epoll + pidfd + readiness pipes,
 *                and serves CLI requests over /run/echelon/titan.sock.
 *
 * Copyright (C) 2025-2026 Omnibox Development Team.
 * Licensed under the GPLv3.
 ******************************************************************************/

#include <array>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <dirent.h>
#include <fcntl.h>
#include <signal.h>
#include <string>
#include <string_view>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <sys/syscall.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <unistd.h>
#include <unordered_map>
#include <vector>

namespace {

constexpr const char *kServiceDir = "/etc/echelon/services";
constexpr const char *kSocketPath = "/run/echelon/titan.sock";
constexpr int         kMaxEvents  = 64;

enum class ServiceType  : uint8_t { Oneshot = 0, Longrun = 1 };
enum class ServiceState : uint8_t { Stopped = 0, Starting = 1, Ready = 2, Failed = 3 };
enum class ControlOp    : uint8_t { List = 1, Start = 2, Stop = 3, Status = 4 };

struct TitanRequest {
    ControlOp op;
    char      target[64];
};

struct ServiceNode {
    std::string              name;
    std::string              exec_line;
    std::vector<std::string> raw_after;
    ServiceType              type       = ServiceType::Longrun;
    ServiceState             state      = ServiceState::Stopped;
    int                      ready_fd_num = -1; /* Child FD number for readiness */

    uint32_t                 unmet_deps = 0;
    std::vector<uint32_t>    dependents;

    pid_t                    pid        = -1;
    int                      pidfd      = -1;
    int                      ready_pipe = -1;   /* Parent read-end */
};

enum class FdKind : uint8_t { ControlSock = 0, PidFd = 1, ReadyPipe = 2 };

struct EpollTag {
    FdKind   kind;
    uint32_t index;
};

static volatile sig_atomic_t g_daemon_stop = 0;

void daemon_sigterm(int) {
    g_daemon_stop = 1;
}

int pidfd_open_sys(pid_t pid, unsigned int flags) {
    return static_cast<int>(syscall(SYS_pidfd_open, pid, flags));
}

int parse_positive_int(std::string_view sv) {
    if (sv.empty()) return -1;
    int val = 0;
    for (char c : sv) {
        if (c < '0' || c > '9') return -1;
        val = val * 10 + (c - '0');
    }
    return val;
}

std::string_view trim(std::string_view sv) {
    while (!sv.empty() && (sv.front() == ' ' || sv.front() == '\t' || sv.front() == '\r' || sv.front() == '\n')) {
        sv.remove_prefix(1);
    }
    while (!sv.empty() && (sv.back() == ' ' || sv.back() == '\t' || sv.back() == '\r' || sv.back() == '\n')) {
        sv.remove_suffix(1);
    }
    return sv;
}

const char *state_str(ServiceState s) {
    switch (s) {
        case ServiceState::Stopped:  return "STOPPED";
        case ServiceState::Starting: return "STARTING";
        case ServiceState::Ready:    return "READY";
        case ServiceState::Failed:   return "FAILED";
    }
    return "UNKNOWN";
}

class TitanSupervisor {
public:
    bool init() {
        epoll_fd_ = epoll_create1(EPOLL_CLOEXEC);
        if (epoll_fd_ < 0) return false;

        if (!setup_control_socket()) return false;
        load_services();
        build_dag();
        return true;
    }

    void boot_initial_wave() {
        for (uint32_t i = 0; i < nodes_.size(); ++i) {
            if (nodes_[i].unmet_deps == 0 && nodes_[i].state == ServiceState::Stopped) {
                launch_service(i);
            }
        }
    }

    void run_loop() {
        std::array<epoll_event, kMaxEvents> events{};

        while (!g_daemon_stop) {
            int n = epoll_wait(epoll_fd_, events.data(), kMaxEvents, -1);
            if (n < 0) {
                if (errno == EINTR) continue;
                break;
            }

            for (int i = 0; i < n; ++i) {
                uint64_t raw = events[i].data.u64;
                auto kind  = static_cast<FdKind>(raw >> 32);
                auto index = static_cast<uint32_t>(raw & 0xFFFFFFFFu);

                if (kind == FdKind::ControlSock) {
                    handle_control_client();
                } else if (kind == FdKind::ReadyPipe) {
                    handle_readiness(index);
                } else if (kind == FdKind::PidFd) {
                    handle_process_exit(index);
                }
            }
        }

        shutdown_all();
    }

private:
    int epoll_fd_ = -1;
    int sock_fd_  = -1;
    std::vector<ServiceNode> nodes_;
    std::unordered_map<std::string_view, uint32_t> name_map_;

    static uint64_t pack_tag(FdKind kind, uint32_t idx) {
        return (static_cast<uint64_t>(kind) << 32) | static_cast<uint64_t>(idx);
    }

    bool add_epoll(int fd, FdKind kind, uint32_t idx) {
        epoll_event ev{};
        ev.events   = EPOLLIN;
        ev.data.u64 = pack_tag(kind, idx);
        return epoll_ctl(epoll_fd_, EPOLL_CTL_ADD, fd, &ev) == 0;
    }

    bool setup_control_socket() {
        unlink(kSocketPath);
        sock_fd_ = socket(AF_UNIX, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);
        if (sock_fd_ < 0) return false;

        sockaddr_un addr{};
        addr.sun_family = AF_UNIX;
        std::strncpy(addr.sun_path, kSocketPath, sizeof(addr.sun_path) - 1);

        if (bind(sock_fd_, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
            close(sock_fd_);
            return false;
        }
        if (listen(sock_fd_, 16) < 0) {
            close(sock_fd_);
            return false;
        }
        return add_epoll(sock_fd_, FdKind::ControlSock, 0);
    }

    void parse_svc_file(const char *path) {
        int fd = open(path, O_RDONLY | O_CLOEXEC);
        if (fd < 0) return;

        char buf[4096];
        ssize_t n = read(fd, buf, sizeof(buf) - 1);
        close(fd);
        if (n <= 0) return;
        buf[n] = '\0';

        ServiceNode node;
        std::string_view content(buf, static_cast<size_t>(n));

        while (!content.empty()) {
            size_t nl = content.find('\n');
            std::string_view line = (nl == std::string_view::npos) ? content : content.substr(0, nl);
            content.remove_prefix((nl == std::string_view::npos) ? content.size() : nl + 1);

            line = trim(line);
            if (line.empty() || line.front() == '#') continue;

            size_t eq = line.find('=');
            if (eq == std::string_view::npos) continue;

            std::string_view key = trim(line.substr(0, eq));
            std::string_view val = trim(line.substr(eq + 1));

            if (key == "name") {
                node.name = std::string(val);
            } else if (key == "exec") {
                node.exec_line = std::string(val);
            } else if (key == "type") {
                node.type = (val == "oneshot") ? ServiceType::Oneshot : ServiceType::Longrun;
            } else if (key == "ready_fd") {
                node.ready_fd_num = parse_positive_int(val);
            } else if (key == "after") {
                while (!val.empty()) {
                    size_t comma = val.find(',');
                    std::string_view dep = trim((comma == std::string_view::npos) ? val : val.substr(0, comma));
                    if (!dep.empty()) node.raw_after.emplace_back(dep);
                    val.remove_prefix((comma == std::string_view::npos) ? val.size() : comma + 1);
                }
            }
        }

        if (!node.name.empty() && !node.exec_line.empty()) {
            nodes_.push_back(std::move(node));
        }
    }

    void load_services() {
        DIR *dir = opendir(kServiceDir);
        if (!dir) return;

        struct dirent *ent;
        while ((ent = readdir(dir)) != nullptr) {
            std::string_view fname(ent->d_name);
            if (fname.size() > 4 && fname.substr(fname.size() - 4) == ".svc") {
                std::string full_path = std::string(kServiceDir) + "/" + std::string(fname);
                parse_svc_file(full_path.c_str());
            }
        }
        closedir(dir);
    }

    void build_dag() {
        name_map_.reserve(nodes_.size());
        for (uint32_t i = 0; i < nodes_.size(); ++i) {
            name_map_[nodes_[i].name] = i;
        }

        for (uint32_t i = 0; i < nodes_.size(); ++i) {
            for (const auto &dep_name : nodes_[i].raw_after) {
                auto it = name_map_.find(dep_name);
                if (it != name_map_.end()) {
                    nodes_[it->second].dependents.push_back(i);
                    nodes_[i].unmet_deps++;
                }
            }
        }
    }

    void mark_ready_and_fanout(uint32_t idx) {
        if (nodes_[idx].state == ServiceState::Ready) return;
        nodes_[idx].state = ServiceState::Ready;

        for (uint32_t dep_idx : nodes_[idx].dependents) {
            if (nodes_[dep_idx].unmet_deps > 0) {
                nodes_[dep_idx].unmet_deps--;
            }
            if (nodes_[dep_idx].unmet_deps == 0 && nodes_[dep_idx].state == ServiceState::Stopped) {
                launch_service(dep_idx);
            }
        }
    }

    bool launch_service(uint32_t idx) {
        auto &node = nodes_[idx];
        if (node.state == ServiceState::Starting || node.state == ServiceState::Ready) {
            return true;
        }

        int ready_pipe[2] = {-1, -1};
        bool use_ready_pipe = (node.type == ServiceType::Longrun && node.ready_fd_num >= 3);
        if (use_ready_pipe && pipe2(ready_pipe, O_CLOEXEC) < 0) {
            return false;
        }

        /* Tokenize exec_line directly for execve() (zero /bin/sh) */
        std::vector<std::string> tokens;
        std::string_view rem(node.exec_line);
        while (!rem.empty()) {
            rem = trim(rem);
            if (rem.empty()) break;
            size_t sp = rem.find(' ');
            tokens.emplace_back((sp == std::string_view::npos) ? rem : rem.substr(0, sp));
            rem.remove_prefix((sp == std::string_view::npos) ? rem.size() : sp + 1);
        }
        if (tokens.empty()) return false;

        std::vector<char *> argv;
        argv.reserve(tokens.size() + 1);
        for (auto &t : tokens) argv.push_back(t.data());
        argv.push_back(nullptr);

        pid_t pid = fork();
        if (pid < 0) {
            if (use_ready_pipe) {
                close(ready_pipe[0]);
                close(ready_pipe[1]);
            }
            return false;
        }

        if (pid == 0) {
            if (use_ready_pipe) {
                close(ready_pipe[0]);
                if (ready_pipe[1] != node.ready_fd_num) {
                    dup2(ready_pipe[1], node.ready_fd_num);
                    close(ready_pipe[1]);
                } else {
                    int flags = fcntl(ready_pipe[1], F_GETFD);
                    fcntl(ready_pipe[1], F_SETFD, flags & ~FD_CLOEXEC);
                }
            }
            setsid();
            execve(argv[0], argv.data(), environ);
            _exit(127);
        }

        node.pid   = pid;
        node.state = ServiceState::Starting;

        node.pidfd = pidfd_open_sys(pid, 0);
        if (node.pidfd >= 0) {
            add_epoll(node.pidfd, FdKind::PidFd, idx);
        }

        if (use_ready_pipe) {
            close(ready_pipe[1]);
            node.ready_pipe = ready_pipe[0];
            add_epoll(node.ready_pipe, FdKind::ReadyPipe, idx);
        } else if (node.type == ServiceType::Longrun) {
            /* No readiness FD declared: mark ready immediately */
            mark_ready_and_fanout(idx);
        }

        return true;
    }

    void stop_service(uint32_t idx) {
        auto &node = nodes_[idx];
        if (node.pid > 0) {
            kill(-node.pid, SIGTERM);
        }
        if (node.ready_pipe >= 0) {
            epoll_ctl(epoll_fd_, EPOLL_CTL_DEL, node.ready_pipe, nullptr);
            close(node.ready_pipe);
            node.ready_pipe = -1;
        }
        node.state = ServiceState::Stopped;
    }

    void handle_readiness(uint32_t idx) {
        auto &node = nodes_[idx];
        char byte = 0;
        ssize_t n = read(node.ready_pipe, &byte, 1);
        epoll_ctl(epoll_fd_, EPOLL_CTL_DEL, node.ready_pipe, nullptr);
        close(node.ready_pipe);
        node.ready_pipe = -1;

        if (n > 0) {
            mark_ready_and_fanout(idx);
        }
    }

    void handle_process_exit(uint32_t idx) {
        auto &node = nodes_[idx];
        int status = 0;
        waitpid(node.pid, &status, WNOHANG);

        if (node.pidfd >= 0) {
            epoll_ctl(epoll_fd_, EPOLL_CTL_DEL, node.pidfd, nullptr);
            close(node.pidfd);
            node.pidfd = -1;
        }
        node.pid = -1;

        if (node.type == ServiceType::Oneshot) {
            if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
                mark_ready_and_fanout(idx);
            } else {
                node.state = ServiceState::Failed;
            }
        } else {
            if (node.state != ServiceState::Stopped) {
                node.state = ServiceState::Failed;
            }
        }
    }

    void handle_control_client() {
        int cfd = accept4(sock_fd_, nullptr, nullptr, SOCK_CLOEXEC);
        if (cfd < 0) return;

        TitanRequest req{};
        ssize_t n = read(cfd, &req, sizeof(req));
        if (n == sizeof(req)) {
            req.target[sizeof(req.target) - 1] = '\0';
            std::string_view target(req.target);

            if (req.op == ControlOp::List) {
                for (const auto &node : nodes_) {
                    dprintf(cfd, "  [%-8s] %s (%s)\n",
                            state_str(node.state),
                            node.name.c_str(),
                            node.type == ServiceType::Oneshot ? "oneshot" : "longrun");
                }
            } else {
                auto it = name_map_.find(target);
                if (it == name_map_.end()) {
                    dprintf(cfd, "error: service '%s' not found\n", req.target);
                } else {
                    uint32_t idx = it->second;
                    if (req.op == ControlOp::Start) {
                        launch_service(idx);
                        dprintf(cfd, "[Titan] started '%s'\n", req.target);
                    } else if (req.op == ControlOp::Stop) {
                        stop_service(idx);
                        dprintf(cfd, "[Titan] stopped '%s'\n", req.target);
                    } else if (req.op == ControlOp::Status) {
                        dprintf(cfd, "%s: %s (pid=%d)\n",
                                req.target, state_str(nodes_[idx].state), static_cast<int>(nodes_[idx].pid));
                    }
                }
            }
        }
        close(cfd);
    }

    void shutdown_all() {
        for (uint32_t i = 0; i < nodes_.size(); ++i) {
            stop_service(i);
        }
        if (sock_fd_ >= 0) close(sock_fd_);
        unlink(kSocketPath);
        if (epoll_fd_ >= 0) close(epoll_fd_);
    }
};

} /* namespace */

/* Called by omni_solaris.c (Tier 1) after fork() */
extern "C" int omni_titan_daemon(void) {
    struct sigaction sa{};
    sa.sa_handler = daemon_sigterm;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGTERM, &sa, nullptr);
    sigaction(SIGINT, &sa, nullptr);

    TitanSupervisor sup;
    if (!sup.init()) {
        dprintf(2, "[Titan] Failed to initialize supervisor.\n");
        return 1;
    }

    sup.boot_initial_wave();
    sup.run_loop();
    return 0;
}

/* CLI entry point: `service {list|start|stop|status} [name]` or `titan --daemon` */
extern "C" int omni_titan_main(int argc, char **argv) {
    if (argc >= 2 && std::string_view(argv[1]) == "--daemon") {
        return omni_titan_daemon();
    }

    if (argc < 2) {
        dprintf(1, "Usage: service {list|start|stop|status} [service_name]\n");
        return 0;
    }

    TitanRequest req{};
    std::string_view action(argv[1]);

    if (action == "list") {
        req.op = ControlOp::List;
    } else if (action == "start") {
        req.op = ControlOp::Start;
    } else if (action == "stop") {
        req.op = ControlOp::Stop;
    } else if (action == "status") {
        req.op = ControlOp::Status;
    } else {
        dprintf(2, "error: unknown action '%s'\n", argv[1]);
        return 1;
    }

    if (req.op != ControlOp::List) {
        if (argc < 3) {
            dprintf(2, "error: service name required\n");
            return 1;
        }
        std::strncpy(req.target, argv[2], sizeof(req.target) - 1);
    }

    int fd = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
    if (fd < 0) {
        dprintf(2, "error: socket() failed\n");
        return 1;
    }

    sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    std::strncpy(addr.sun_path, kSocketPath, sizeof(addr.sun_path) - 1);

    if (connect(fd, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
        dprintf(2, "error: cannot connect to Titan daemon at %s\n", kSocketPath);
        close(fd);
        return 1;
    }

    ssize_t w = write(fd, &req, sizeof(req));
    (void)w;

    char buf[1024];
    ssize_t n;
    while ((n = read(fd, buf, sizeof(buf))) > 0) {
        ssize_t out = write(1, buf, static_cast<size_t>(n));
        (void)out;
    }

    close(fd);
    return 0;
}
