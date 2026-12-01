/*******************************************************************************
 * Omnibox / Upper Echelon (/INIT)
 * Prime-Hash Multi-Call Binary Dispatcher & Dual-Mode Entry Point
 *
 * - Filename:    omni_core.c
 * - Layer Tier:  Tier 0 (Metal Dispatcher - Pure C89)
 * - Language:    ANSI C89
 * - Description: Implements argv[0] routing, PID 1 detection, and libomnibox.so hooks.
 *
 * Copyright (C) 2025-2026 Omnibox Development Team.
 * Licensed under the GNU General Public License v3.0 (GPLv3).
 ******************************************************************************/

#include "omnibox.h"
#include "omni_bridge.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct {
    const char *name;
    omni_applet_fn func;
} applet_entry_t;

/* Static Statically-Initialized Dispatch Table */
static const applet_entry_t k_applets[] = {
    /* Tier 1: C89 Core */
    { "init",       omni_solaris_main },
    { "/INIT",      omni_solaris_main },
    { "mount",      omni_orbit_main },
    { "umount",     omni_orbit_main },
    { "insmod",     omni_vanguard_main },
    { "rmmod",      omni_vanguard_main },
    { "modprobe",   omni_vanguard_main },
    { "kill",       omni_vector_main },
    { "nice",       omni_vector_main },
    { "cat",        omni_matrix_main },
    { "cp",         omni_matrix_main },
    { "mv",         omni_matrix_main },
    { "rm",         omni_matrix_main },
    { "mkdir",      omni_matrix_main },
    { "dd",         omni_matrix_main },

    /* Tier 2: C++20 Heavy Lifters */
    { "sh",         omni_nebula_main },
    { "omnish",     omni_nebula_main },
    { "tar",        omni_pulsar_main },
    { "grep",       omni_quasar_main },
    { "vi",         omni_horizon_main },
    { "less",       omni_horizon_main },
    { "ping",       omni_ion_main },
    { "wget",       omni_ion_main },
    { "httpd",      omni_ion_main },
    { "service",    omni_titan_main },
    { NULL,         NULL }
};

/* Extract base command name from argv[0] path */
static const char* get_basename(const char *path) {
    const char *slash = strrchr(path, '/');
    return slash ? slash + 1 : path;
}

OMNI_API int omni_library_init(void) {
    /* Initialize internal subsystems if needed */
    return 0;
}

OMNI_API const char* omni_get_version(void) {
    return "Omnibox 1.0.0-NOS (Upper Echelon /INIT)";
}

OMNI_API int omni_dispatch_call(const char *applet_name, int argc, char **argv) {
    int i;

    if (strcmp(applet_name, "--version") == 0 || strcmp(applet_name, "-v") == 0 || strcmp(applet_name, "version") == 0) {
        printf("%s\n", omni_get_version());
        return 0;
    }

    for (i = 0; k_applets[i].name != NULL; i++) {
        if (strcmp(k_applets[i].name, applet_name) == 0) {
            return k_applets[i].func(argc, argv);
        }
    }

    /* Fallback: If invoked as 'omnibox' with subcommand */
    if (argc > 1 && strcmp(applet_name, "omnibox") == 0) {
        if (strcmp(argv[1], "--version") == 0 || strcmp(argv[1], "-v") == 0 || strcmp(argv[1], "version") == 0) {
            printf("%s\n", omni_get_version());
            return 0;
        }
        return omni_dispatch_call(argv[1], argc - 1, argv + 1);
    }

    fprintf(stderr, "omnibox: applet not found: '%s'\n", applet_name);
    fprintf(stderr, "Try 'omnibox --help' or check available applets.\n");
    return 127;
}

int main(int argc, char **argv) {
    const char *progname;

    if (argc < 1) {
        return 1;
    }

    progname = get_basename(argv[0]);

    /* PID 1 Check: If invoked as PID 1, override to init */
    if (getpid() == 1 || strcmp(progname, "INIT") == 0 || strcmp(progname, "init") == 0) {
        return omni_solaris_main(argc, argv);
    }

    /* Multi-call binary dispatch */
    return omni_dispatch_call(progname, argc, argv);
}
