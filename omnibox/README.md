================================================================================
OMNIBOX SOURCE DIRECTORY (`omnibox/omnibox/source/`)
================================================================================

This directory houses every source file and design document for Omnibox in a 
completely flat structure. Source files are named after science fiction outer 
space concepts prefixed with "omni-" (avoiding spiritual terms like "omnia").

SCI-FI MODULE INVENTORY & RESPONSIBILITIES:

[TIER 0 & 1: PURE C89 — METAL, KERNEL & PID 1 CORE]
- omni_core.c     -> argv[0] multi-call binary dispatcher (perfect/prime hash router)
- omni_bridge.h   -> Clean extern "C" ABI bridge between C89 core and C++ heavy lifters
- omni_solaris.c  -> PID 1 Upper Echelon root init, signal reaper, and boot runlevels
- omni_orbit.c    -> Filesystem mount, pivot_root, and virtual filesystem wrappers
- omni_vanguard.c -> Kernel module loading and dependency resolution (insmod, rmmod, modprobe)
- omni_vector.c   -> Process control and signaling (kill, killall, nice, ionice)
- omni_matrix.c   -> Core file operations (cat, cp, mv, rm, mkdir, touch, dd)

[TIER 2: PURE C++ (C++20) — HEAVY LIFTERS VIA C89 FFI]
- omni_nebula.cc  -> Interactive POSIX shell and execution engine
- omni_pulsar.cc  -> Archive and compression orchestration (tar, ar, cpio, gzip, xz)
- omni_quasar.cc  -> High-speed text pattern matching and search engine (SIMD grep)
- omni_horizon.cc -> Lightweight text editor and file pager (vi / less)
- omni_ion.cc     -> Network configuration, ping, lightweight httpd, and wget fetch client
- omni_index.cc   -> Pre-compiled binary Patricia Trie autocomplete engine
- omni_titan.cc   -> Service dependency graph and daemon supervisor

[ARCHITECTURAL TEXT MAPS]
- more_detailed_busybox_map.txt
- more_detailed_omnibox_map.txt
- omnibox_logic.txt
================================================================================
