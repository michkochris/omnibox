# Omnibox / Upper Echelon (`/INIT`)

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)
[![Architecture](https://img.shields.io/badge/Architecture-3--Layer-orange.svg)]()
[![Compiler](https://img.shields.io/badge/Compiler-Clang%2FLLVM-purple.svg)]()
[![AI Architect](https://img.shields.io/badge/AI%20Architect-Gemini%20💎-2b3137.svg)]()

> **The "Nitrous Oxide (NOS)" Engine for Linux Userspace.**  
> *A 100% clean-room, GPLv3 unified multi-call binary, root PID 1 init system (`/INIT`), and high-performance shared systems library (`libomnibox.so`).*

---

## 🚀 Executive Overview

**Omnibox** is engineered to incinerate the performance bottlenecks, macro-heavy spaghetti code, and architectural bloat of legacy multi-call binaries (such as BusyBox) through rigorous scientific engineering and uncompromising compiler synergy. 

Designed and architected with **Gemini 💎** as the primary AI coding agent, Omnibox introduces a pristine 3-layer architecture, human-understandable sci-fi outer space module naming, and a Clang-only Link-Time Optimization (LTO) pipeline with zero nested directory bloat.

---

## 🏛️ The 3-Layer Architectural Stack

All implementation files sit **completely flat** inside the root `omnibox/` directory, while all build outputs and binaries are cleanly staged into the `_install/` directory:

| Layer | Language | Modules | Core Responsibility |
| :--- | :--- | :--- | :--- |
| **Layer 1: Metal & Kernel Floor** | **Pure C89** | `omni_core.c`<br>`omni_solaris.c`<br>`omni_orbit.c`<br>`omni_vanguard.c`<br>`omni_vector.c`<br>`omni_matrix.c` | **PID 1 & Syscalls:** Direct Linux syscall wrappers, Upper Echelon PID 1 root initialization (`omni_solaris.c`), signal reaping (`SIGCHLD`), mounts (`omni_orbit.c`), module loading (`omni_vanguard.c`), signaling (`omni_vector.c`), and core file primitives (`omni_matrix.c`). Zero heap allocation (`malloc`-free) in PID 1. |
| **Layer 2: FFI & Master Header** | **C89 / C++** | `omni_bridge.h`<br>`omnibox.h` | **Interoperability:** Flat `extern "C"` ABI bridge connecting the C89 dispatcher to C++ subsystems, plus the single master header (`omnibox.h`) for `libomnibox.so` consumers. |
| **Layer 3: Heavy Lifters** | **Pure C++20** | `omni_nebula.cc`<br>`omni_pulsar.cc`<br>`omni_quasar.cc`<br>`omni_horizon.cc`<br>`omni_ion.cc`<br>`omni_index.cc`<br>`omni_titan.cc` | **Complex State & Logic:** POSIX shell (`omnish`), multi-threaded archive streaming (`tar`), SIMD text pattern matching (`grep`), text editor (`vi`), network stack (`ping`/`httpd`/`wget`), hybrid binary autocomplete Patricia Trie, and daemon supervisor. |

---

## 🛠️ Build & Staging (`_install/`)

Omnibox enforces a strict **Clang-Only** build system utilizing LLVM IR unification, ThinLTO (`-flto=thin`), `-fno-semantic-interposition`, and `lld`. All deliverables are cleanly staged into `_install/`:

```bash
# 1. Clone repository
git clone https://github.com/YOUR_USERNAME/omnibox.git
cd omnibox/omnibox

# 2. Build and stage binaries, shared library, and master header into _install/
make all

# 3. Generate standalone applet symlinks inside _install/bin/
make applets

# Build static musl libc binary
make all STATIC=1

# Debug build (-g -O0)
make all DEBUG=1

# Deep clean all intermediates and staging directory
make clean-all
```

### Staged Artifact Layout (`_install/`):
* `_install/bin/omnibox` — Master multi-call binary
* `_install/bin/init`, `mount`, `sh`, `tar`, `grep`, `vi`, `ping` — Standalone applet symlinks
* `_install/lib/libomnibox.so` — Reusable shared systems library
* `_install/include/omnibox.h` — Single master export header

---

## 💎 Using `libomnibox.so` in External Projects

External C and C++ developers can embed Omnibox's high-speed engine directly into their own applications by including the single master header:

```c
#include "omnibox.h"

int main() {
    // Initialize library
    omni_library_init();
    
    // Invoke applets programmatically
    char *argv[] = { "tar", "-xf", "archive.tar", NULL };
    omni_dispatch_call("tar", 3, argv);
    
    return 0;
}
```

---

## 📜 License

Omnibox is 100% free software licensed under the **GNU General Public License v3.0 (GPLv3)**. See the [LICENSE](file:///wsl.localhost/kali-linux/home/michkochris/omnibox/LICENSE) file for details.
