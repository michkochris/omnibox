/*******************************************************************************
 * Omnibox / Upper Echelon (/INIT)
 * Tier 1: PID 1 Root Initialization & Signal Reaper (Pure C89 / ISO C90)
 *
 * - Filename:    omni_solaris.c
 * - Layer Tier:  Tier 1 (Kernel & Metal Floor)
 * - Language:    ANSI C89 (Zero Heap Allocation / malloc-free)
 * - Description: Implements PID 1 bootstrap, virtual FS mount order, SIGCHLD
 *                zombie reaping loop, and runlevel orchestration.
 *
 * Copyright (C) 2025-2026 Omnibox Development Team.
 * Licensed under the GPLv3.
 ******************************************************************************/

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/mount.h>
#include <signal.h>
#include <errno.h>

/* Zero-heap signal-safe zombie reapers and supervisor state */
static volatile sig_atomic_t g_shutdown_requested = 0;

static void sigchld_handler(int signo) {
    int saved_errno = errno;
    pid_t pid;
    int status;

    (void)signo;
    /* Non-blocking reap loop for all zombie children */
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        /* Reaped successfully - async-signal-safe */
    }
    errno = saved_errno;
}

static void sigterm_handler(int signo) {
    (void)signo;
    g_shutdown_requested = 1;
}

static int bootstrap_virtual_filesystems(void) {
    /* Stage 0: Essential virtual file systems required for userspace operation */
    struct {
        const char *source;
        const char *target;
        const char *filesystem;
        unsigned long flags;
        const char *data;
    } mounts[] = {
        { "proc",  "/proc",  "proc",  MS_NOSUID | MS_NOEXEC | MS_NODEV, NULL },
        { "sysfs", "/sys",   "sysfs", MS_NOSUID | MS_NOEXEC | MS_NODEV, NULL },
        { "devtmpfs", "/dev", "devtmpfs", MS_NOSUID, "mode=0755" },
        { NULL, NULL, NULL, 0, NULL }
    };

    int i;
    for (i = 0; mounts[i].target != NULL; i++) {
        if (mount(mounts[i].source, mounts[i].target, mounts[i].filesystem, mounts[i].flags, mounts[i].data) < 0) {
            /* If mount fails (e.g. not PID 1 during testing), log warning but continue */
            fprintf(stderr, "[Upper Echelon /INIT] Warning: Failed to mount %s on %s (errno: %d)\n",
                    mounts[i].source, mounts[i].target, errno);
        } else {
            printf("[Upper Echelon /INIT] Mounted %s -> %s\n", mounts[i].source, mounts[i].target);
        }
    }
    return 0;
}

int omni_solaris_main(int argc, char **argv) {
    struct sigaction sa_chld;
    struct sigaction sa_term;

    (void)argc;
    (void)argv;

    printf("=================================================================\n");
    printf(" Upper Echelon (/INIT) — Sovereign PID 1 Initialization Engine\n");
    printf(" Pure C89 Metal Floor | Zero Heap Allocation | Nitrous Oxide NOS\n");
    printf("=================================================================\n");

    /* Verify PID 1 authority or standalone testing mode */
    if (getpid() == 1) {
        printf("[Upper Echelon /INIT] Confirmed running as PID 1.\n");
    } else {
        printf("[Upper Echelon /INIT] Warning: Executed with PID %d (Not PID 1).\n", (int)getpid());
    }

    /* Step 1: Bootstrap virtual filesystems */
    bootstrap_virtual_filesystems();

    /* Step 2: Install deterministic signal handlers */
    memset(&sa_chld, 0, sizeof(sa_chld));
    sa_chld.sa_handler = sigchld_handler;
    sigemptyset(&sa_chld.sa_mask);
    sa_chld.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    if (sigaction(SIGCHLD, &sa_chld, NULL) < 0) {
        perror("[Upper Echelon /INIT] sigaction SIGCHLD failed");
    }

    memset(&sa_term, 0, sizeof(sa_term));
    sa_term.sa_handler = sigterm_handler;
    sigemptyset(&sa_term.sa_mask);
    sa_term.sa_flags = SA_RESTART;
    sigaction(SIGTERM, &sa_term, NULL);
    sigaction(SIGINT, &sa_term, NULL); /* Ctrl-Alt-Del / Int */

    printf("[Upper Echelon /INIT] Entering permanent PID 1 supervision loop.\n");

    /* Step 3: Eternal PID 1 Supervision & Zombie Reaping Loop (malloc-free) */
    while (!g_shutdown_requested) {
        pause(); /* Wait for signals (SIGCHLD zombie reaping, etc.) */
    }

    printf("[Upper Echelon /INIT] Shutdown signal received. Syncing disks and halting...\n");
    sync();

    return 0;
}
