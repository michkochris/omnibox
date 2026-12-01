/*******************************************************************************
 * Omnibox / Upper Echelon (/INIT)
 * Internal FFI Bridge Header (C89 <-> C++20)
 *
 * - Filename:    omni_bridge.h
 * - Layer Tier:  Tier 2 (Internal ABI Bridge)
 * - Language:    ANSI C89 / C++ Compatible
 * - Description: Declares flat extern "C" bindings connecting C89 dispatch to C++ heavy lifters.
 *
 * Copyright (C) 2025-2026 Omnibox Development Team.
 * Licensed under the GNU General Public License v3.0 (GPLv3).
 ******************************************************************************/

#ifndef OMNI_BRIDGE_H
#define OMNI_BRIDGE_H

#ifdef __cplusplus
extern "C" {
#endif

/* Tier 1: C89 Core Entry Points */
int omni_solaris_main(int argc, char **argv); /* PID 1 Init */
int omni_orbit_main(int argc, char **argv);   /* Mount & FS */
int omni_vanguard_main(int argc, char **argv);/* Modules */
int omni_vector_main(int argc, char **argv);  /* Process control */
int omni_matrix_main(int argc, char **argv);  /* Coreutils */

/* Tier 2: C++20 Heavy Lifter FFI Entry Points */
int omni_nebula_main(int argc, char **argv);  /* Shell / Omniash */
int omni_pulsar_main(int argc, char **argv);  /* Tar / Archive */
int omni_quasar_main(int argc, char **argv);  /* SIMD Grep & Sed */
int omni_horizon_main(int argc, char **argv); /* Vi / Less */
int omni_ion_main(int argc, char **argv);     /* Network / Wget */
int omni_titan_main(int argc, char **argv);   /* Supervisor */
int omni_tui_main(int argc, char **argv);     /* ANSI TUI & ASCII Art */

/* Autocomplete Trie Query FFI */
int omni_autocomplete_query(const char *prefix, char ***results_out);

#ifdef __cplusplus
}
#endif

#endif /* OMNI_BRIDGE_H */
