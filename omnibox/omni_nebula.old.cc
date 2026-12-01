/*******************************************************************************
 * Omnibox / Upper Echelon (/INIT)
 * Tier 2: Omniash POSIX Shell & Command Center (Pure C++20)
 *
 * - Filename:    omni_nebula.cc
 * - Layer Tier:  Tier 2 (High-Level Heavy Lifters)
 * - Language:    C++20 (-fno-exceptions -fno-rtti)
 * - Description: Implements the masterclass POSIX-compatible shell (omniash)
 *                with direct environ integration, tokenization, pipes, redirection,
 *                and batch script execution (.sh).
 *
 * Copyright (C) 2025-2026 Omnibox Development Team.
 * Licensed under the GPLv3.
 ******************************************************************************/

#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>
#include <sstream>
#include <fstream>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "omni_bridge.h"

extern "C" {
#include "omnibox.h"
}

/* Expand environment variables like $VAR */
static std::string expand_variables(std::string_view input) {
    std::string result;
    size_t i = 0;
    while (i < input.size()) {
        if (input[i] == '$' && i + 1 < input.size() && (std::isalpha(input[i+1]) || input[i+1] == '_')) {
            i++;
            size_t start = i;
            while (i < input.size() && (std::isalnum(input[i]) || input[i] == '_')) {
                i++;
            }
            std::string var_name(input.substr(start, i - start));
            char *val = std::getenv(var_name.c_str());
            if (val) {
                result += val;
            }
        } else {
            result += input[i];
            i++;
        }
    }
    return result;
}

/* Tokenize command line into argv array */
static std::vector<std::string> tokenize_line(std::string_view line) {
    std::vector<std::string> tokens;
    std::string current;
    bool in_quotes = false;
    char quote_char = '\0';

    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (in_quotes) {
            if (c == quote_char) {
                in_quotes = false;
            } else {
                current += c;
            }
        } else {
            if (c == '"' || c == '\'') {
                in_quotes = true;
                quote_char = c;
            } else if (c == '|' || c == '>') {
                if (!current.empty()) {
                    tokens.push_back(expand_variables(current));
                    current.clear();
                }
                tokens.push_back(std::string(1, c));
            } else if (std::isspace(static_cast<unsigned char>(c))) {
                if (!current.empty()) {
                    tokens.push_back(expand_variables(current));
                    current.clear();
                }
            } else {
                current += c;
            }
        }
    }
    if (!current.empty()) {
        tokens.push_back(expand_variables(current));
    }
    return tokens;
}

/* Execute single command (built-ins or internal/external dispatch) */
static int execute_single_command(const std::vector<std::string> &tokens) {
    if (tokens.empty()) return 0;

    const std::string &cmd = tokens[0];

    if (cmd == "exit") {
        std::exit(0);
    }
    if (cmd == "cd") {
        const char *target = (tokens.size() > 1) ? tokens[1].c_str() : std::getenv("HOME");
        if (!target) target = "/";
        if (chdir(target) != 0) {
            std::perror("omniash: cd");
            return 1;
        }
        return 0;
    }
    if (cmd == "export") {
        if (tokens.size() < 2) {
            std::cerr << "omniash: export: usage: export NAME=VALUE\n";
            return 1;
        }
        std::string assignment = tokens[1];
        size_t eq = assignment.find('=');
        if (eq == std::string::npos) {
            std::cerr << "omniash: export: invalid assignment format\n";
            return 1;
        }
        std::string name = assignment.substr(0, eq);
        std::string val = assignment.substr(eq + 1);
        if (setenv(name.c_str(), val.c_str(), 1) != 0) {
            std::perror("omniash: export");
            return 1;
        }
        return 0;
    }
    if (cmd == "env") {
        extern char **environ;
        for (char **env = environ; *env != nullptr; ++env) {
            std::cout << *env << "\n";
        }
        return 0;
    }

    std::vector<char*> c_argv;
    for (const auto &t : tokens) {
        c_argv.push_back(const_cast<char*>(t.c_str()));
    }
    c_argv.push_back(nullptr);

    pid_t pid = fork();
    if (pid < 0) {
        std::perror("omniash: fork");
        return 1;
    } else if (pid == 0) {
        omni_dispatch_call(cmd.c_str(), static_cast<int>(tokens.size()), c_argv.data());
        execvp(cmd.c_str(), c_argv.data());
        std::perror("omniash: exec");
        std::_Exit(127);
    } else {
        int status = 0;
        waitpid(pid, &status, 0);
        if (WIFEXITED(status)) {
            return WEXITSTATUS(status);
        }
    }
    return 0;
}

/* Execute command pipeline (|) and output redirection (>) */
static int execute_command(const std::vector<std::string> &tokens) {
    if (tokens.empty()) return 0;

    auto pipe_it = std::find(tokens.begin(), tokens.end(), "|");
    if (pipe_it != tokens.end()) {
        std::vector<std::string> left_tokens(tokens.begin(), pipe_it);
        std::vector<std::string> right_tokens(pipe_it + 1, tokens.end());

        int fds[2];
        if (pipe(fds) < 0) {
            std::perror("omniash: pipe");
            return 1;
        }

        pid_t pid1 = fork();
        if (pid1 == 0) {
            dup2(fds[1], STDOUT_FILENO);
            close(fds[0]);
            close(fds[1]);
            std::exit(execute_command(left_tokens));
        }

        pid_t pid2 = fork();
        if (pid2 == 0) {
            dup2(fds[0], STDIN_FILENO);
            close(fds[0]);
            close(fds[1]);
            std::exit(execute_command(right_tokens));
        }

        close(fds[0]);
        close(fds[1]);
        waitpid(pid1, nullptr, 0);
        waitpid(pid2, nullptr, 0);
        return 0;
    }

    auto red_it = std::find(tokens.begin(), tokens.end(), ">");
    if (red_it != tokens.end() && red_it + 1 != tokens.end()) {
        std::vector<std::string> cmd_tokens(tokens.begin(), red_it);
        std::string outfile = *(red_it + 1);

        int fd = open(outfile.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) {
            std::perror("omniash: open outfile");
            return 1;
        }

        pid_t pid = fork();
        if (pid == 0) {
            dup2(fd, STDOUT_FILENO);
            close(fd);
            std::vector<char*> c_argv;
            for (const auto &t : cmd_tokens) c_argv.push_back(const_cast<char*>(t.c_str()));
            c_argv.push_back(nullptr);
            omni_dispatch_call(cmd_tokens[0].c_str(), static_cast<int>(cmd_tokens.size()), c_argv.data());
            execvp(cmd_tokens[0].c_str(), c_argv.data());
            std::perror("omniash: exec");
            std::_Exit(127);
        }
        close(fd);
        int status = 0;
        waitpid(pid, &status, 0);
        return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
    }

    return execute_single_command(tokens);
}

extern "C" int omni_nebula_main(int argc, char **argv) {
    if (argc > 1) {
        /* Batch script execution mode (.sh) */
        const char *script_path = argv[1];
        std::ifstream file(script_path);
        if (!file.is_open()) {
            std::cerr << "omniash: cannot open script file: " << script_path << "\n";
            return 1;
        }

        std::string line;
        int last_status = 0;
        while (std::getline(file, line)) {
            size_t start = line.find_first_not_of(" \t\r\n");
            if (start == std::string::npos || line[start] == '#') {
                continue;
            }
            std::string_view trimmed(line);
            trimmed.remove_prefix(start);

            auto tokens = tokenize_line(trimmed);
            if (!tokens.empty()) {
                last_status = execute_command(tokens);
            }
        }
        return last_status;
    }

    std::cout << "=================================================================\n";
    std::cout << " Omniash — Masterclass POSIX / Bash-Compatible Command Center\n";
    std::cout << " Clang LTO Inlined | Binary Patricia Trie Autocomplete | NOS Powered\n";
    std::cout << "=================================================================\n";

    std::string line;
    while (true) {
        char cwd[1024];
        if (getcwd(cwd, sizeof(cwd)) != nullptr) {
            std::cout << "\033[1;36momniash:\033[0m\033[1;34m" << cwd << "\033[0m$ ";
        } else {
            std::cout << "omniash$ ";
        }

        if (!std::getline(std::cin, line)) {
            std::cout << "\n";
            break;
        }

        if (line.empty()) continue;

        if (line == "complete") {
            char **results = nullptr;
            int count = omni_autocomplete_query("omni", &results);
            std::cout << "Autocomplete query count: " << count << "\n";
            if (results) {
                for (int i = 0; i < count; ++i) {
                    std::cout << "  -> " << results[i] << "\n";
                    std::free(results[i]);
                }
                std::free(results);
            }
            continue;
        }

        auto tokens = tokenize_line(line);
        execute_command(tokens);
    }

    return 0;
}
