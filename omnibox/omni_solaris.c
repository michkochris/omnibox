/*******************************************************************************
 * Omnibox / Echelon (/INIT)
 * Tier 1: PID 1 Root Initialization & Signal Reaper (Pure C89 / ISO C90)
 *
 * - Filename:    omni_solaris.c
 * - Layer Tier:  Tier 1 (Kernel & Metal Floor)
 * - Language:    ANSI C89 (Zero Heap Allocation / malloc-free / zero stdio)
 * - Description: PID 1 bootstrap, virtual FS mounts, atomic sigsuspend loop,
 *                tracked Upper Echelon supervisor respawn, and clean reboot(2).
 *
 * Copyright (C) 2025-2026 Omnibox Development Team.
 * Licensed under the GPLv3.
 ******************************************************************************/

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <string.h>
#include <sys/mount.h>
#include <sys/reboot.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

/* C89 -> C++20 FFI entry point (defined in omni_titan.cc) */
extern int omni_titan_daemon(void);

#define MAX_TITAN_CRASHES 5

/* Zero-heap async-signal-safe state */
static volatile sig_atomic_t g_shutdown_mode = 0; /* 1 = poweroff, 2 = reboot */
static volatile sig_atomic_t g_titan_died    = 0;
static volatile pid_t        g_titan_pid     = -1;

static void write_str(int fd, const char *s) {
    size_t len;
    ssize_t unused;

    if (s == NULL) {
        return;
    }
    len = strlen(s);
    unused = write(fd, s, len);
    (void)unused;
}

static void sigchld_handler(int signo) {
    int saved_errno;
    pid_t pid;
    int status;

    saved_errno = errno;
    (void)signo;

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        if (pid == g_titan_pid) {
            g_titan_pid = -1;
            g_titan_died = 1;
        }
    }
    errno = saved_errno;
}

static void sigterm_handler(int signo) {
    (void)signo;
    g_shutdown_mode = 1; /* Poweroff */
}

static void sigint_handler(int signo) {
    (void)signo;
    g_shutdown_mode = 2; /* Reboot (Ctrl-Alt-Del) */
}

static void bootstrap_virtual_filesystems(void) {
    struct mount_spec {
        const char *source;
        const char *target;
        const char *fstype;
        unsigned long flags;
        const char *data;
    };

    static const struct mount_spec mounts[] = {
        { "proc",     "/proc", "proc",     MS_NOSUID | MS_NOEXEC | MS_NODEV, NULL        },
        { "sysfs",    "/sys",  "sysfs",    MS_NOSUID | MS_NOEXEC | MS_NODEV, NULL        },
        { "devtmpfs", "/dev",  "devtmpfs", MS_NOSUID,                        "mode=0755" },
        { "tmpfs",    "/run",  "tmpfs",    MS_NOSUID | MS_NODEV,             "mode=0755" },
        { NULL,       NULL,    NULL,       0,                                NULL        }
    };

    int i;
    for (i = 0; mounts[i].target != NULL; i++) {
        if (mount(mounts[i].source, mounts[i].target, mounts[i].fstype,
                  mounts[i].flags, mounts[i].data) < 0) {
            if (errno != EBUSY) {
                write_str(2, "[Echelon /INIT] Warning: mount failed for ");
                write_str(2, mounts[i].target);
                write_str(2, "\n");
            }
        }
    }

    /* Runtime directory for Titan control socket and live state */
    if (mkdir("/run/echelon", 0755) < 0 && errno != EEXIST) {
        write_str(2, "[Echelon /INIT] Warning: could not create /run/echelon\n");
    }
}

static pid_t spawn_upper_echelon(void) {
    pid_t pid;

    pid = fork();
    if (pid < 0) {
        write_str(2, "[Echelon /INIT] Error: fork() for Upper Echelon failed\n");
        return -1;
    }

    if (pid == 0) {
        sigset_t empty_mask;
        sigemptyset(&empty_mask);
        sigprocmask(SIG_SETMASK, &empty_mask, NULL);

        _exit(omni_titan_daemon());
    }

    return pid;
}

static void spawn_rescue_shell(void) {
    pid_t pid;
    char *argv_ash[2];
    char *argv_sh[2];
    char *envp[2];

    argv_ash[0] = "/bin/omniash";
    argv_ash[1] = NULL;
    argv_sh[0]  = "/bin/sh";
    argv_sh[1]  = NULL;
    envp[0]     = "PATH=/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin";
    envp[1]     = NULL;

    write_str(2, "[Echelon /INIT] Upper Echelon unstable. Dropping to rescue shell.\n");

    pid = fork();
    if (pid == 0) {
        sigset_t empty_mask;
        sigemptyset(&empty_mask);
        sigprocmask(SIG_SETMASK, &empty_mask, NULL);

        setsid();
        execve(argv_ash[0], argv_ash, envp);
        execve(argv_sh[0], argv_sh, envp);
        _exit(127);
    }
}

int omni_solaris_main(int argc, char **argv) {
    struct sigaction sa_chld;
    struct sigaction sa_term;
    struct sigaction sa_int;
    sigset_t block_mask;
    sigset_t wait_mask;
    int is_pid1;
    int crash_count;

    (void)argc;
    (void)argv;

    is_pid1 = (getpid() == 1);
    crash_count = 0;

    write_str(1, "[Echelon /INIT] Pure C89 Metal Floor online.\n");

    if (is_pid1) {
        bootstrap_virtual_filesystems();
    } else {
        write_str(1, "[Echelon /INIT] Running in non-PID 1 test mode.\n");
        mkdir("/run/echelon", 0755);
    }

    /* Block managed signals before installing handlers to avoid races */
    sigemptyset(&block_mask);
    sigaddset(&block_mask, SIGCHLD);
    sigaddset(&block_mask, SIGTERM);
    sigaddset(&block_mask, SIGINT);
    sigprocmask(SIG_BLOCK, &block_mask, &wait_mask);

    memset(&sa_chld, 0, sizeof(sa_chld));
    sa_chld.sa_handler = sigchld_handler;
    sigemptyset(&sa_chld.sa_mask);
    sa_chld.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    sigaction(SIGCHLD, &sa_chld, NULL);

    memset(&sa_term, 0, sizeof(sa_term));
    sa_term.sa_handler = sigterm_handler;
    sigemptyset(&sa_term.sa_mask);
    sa_term.sa_flags = 0;
    sigaction(SIGTERM, &sa_term, NULL);

    memset(&sa_int, 0, sizeof(sa_int));
    sa_int.sa_handler = sigint_handler;
    sigemptyset(&sa_int.sa_mask);
    sa_int.sa_flags = 0;
    sigaction(SIGINT, &sa_int, NULL);

    /* Launch Tier 2 (Upper Echelon / Titan) */
    g_titan_pid = spawn_upper_echelon();

    /* Atomic PID 1 supervision & zombie reaping loop */
    while (g_shutdown_mode == 0) {
        if (g_titan_died) {
            g_titan_died = 0;
            crash_count++;
            if (crash_count <= MAX_TITAN_CRASHES) {
                write_str(2, "[Echelon /INIT] Upper Echelon exited; respawning...\n");
                sleep(1);
                g_titan_pid = spawn_upper_echelon();
            } else {
                spawn_rescue_shell();
                crash_count = 0;
            }
        }
        sigsuspend(&wait_mask);
    }

    /* Clean shutdown sequence */
    write_str(1, "[Echelon /INIT] Shutdown requested. Stopping services...\n");

    if (g_titan_pid > 0) {
        kill(g_titan_pid, SIGTERM);
    }

    if (is_pid1) {
        kill(-1, SIGTERM);
        sleep(2);
        kill(-1, SIGKILL);
        sync();

        if (g_shutdown_mode == 2) {
            reboot(RB_AUTOBOOT);
        } else {
            reboot(RB_POWER_OFF);
        }

        /* Never return from PID 1 */
        for (;;) {
            pause();
        }
    }

    /* Non-PID 1 test mode exit */
    if (g_titan_pid > 0) {
        waitpid(g_titan_pid, NULL, 0);
    }
    return 0;
}
