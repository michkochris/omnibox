# <img src="./docs/gemini-svg.svg" width="32" height="32" align="absmiddle" alt="Omnibox" /> Omnibox multi-call binary

   **Full-featured applets: Unlike size-constrained multi-call tools, **omnibox** does not optimize for tiny applet footprints and builds extended clean-room implementations of full-featured desktop utility suites.**

🛡️ **GPLv3:** is the platinum shield of open source software and freedom—turning code into a permanent public asset that protects builders and users from patent warfare and locked-down hardware.

🪐 **Echelon /INIT upper echelon init**

   **Two-tier split:** omni_solarus.c (low-level pure C89, zero-heap PID 1) and omni_titan.cc (high-level C++20 FFI supervisor)

   **Echelon** is a two-tier, self-healing Linux init and supervision architecture built inside omnibox: first a zero-heap pure C89 PID 1 core (omni_solarus.c, /INIT) handles early mounts, coldplug, and fault recovery ladders, while a full-featured C++20 FFI supervisor (omni_titan.cc, Upper Echelon) provides service lifecycle supervision, dependency ordering, daemon orchestration, and OMNI-SPEECH IPC coordination.

☯︎ **The (omni-science) of omniash**, the **omnibox** shell, is that it is ("**everywhere, with-in, built-in**")—silently sitting inside **omnibox,** all around, all knowing of things that concern a **basic Linux system.** At first glance, it looks like some tiny insignificant **sh** just sitting there, Zero-noise / Zero-day, asking for nothing. Until you actually use it. Beneath that silent surface is **high-grade, computer-science-level engineering in pure C89, bridged by a C++ FFI, and fused together with Clang-only optimizations.**

<small>☯︎ **"So that when you use it, you realize it isn't just tagging-along, it's taking over..."**</small>

<small>☯︎ **"omniash is a surprisingly superior, strictly POSIX-compliant powerhouse shell that rivals Bash by somehow eliminating everything Bash got wrong through precise, systematic design choices."**</small>

<small>🔍 **"This is the truth:** what this is turning into is nothing like I’ve ever seen in **systems development.** The word **omni** isn’t just a prefix anymore—it’s the **entire reality of the architecture."** <sub> [Christopher Michko](#) </sub></small>

> [!CAUTION]
> `BUILD STATE:` `SLOW STABLE`  
> `STATUS:` `[█████░░░░░░░░░░░] 30%` `PRGRESS: SLOW STABLE`
> ```text
> [!] Long-term architectural design choices to make.
> ```
> ⚡ Long-haul, deliberate build. Expect deep structural additions until `v1.0` breaks...

🧊 **Omnibox** is truly a high octane, high performance pure c89 low level core and extended c++ FFI clang highly optimized multi-call binary with extended features for individual applets.

💻**Omnibox** actively abandons the outdated standard of crippling applet capabilities just to save a few kilobytes. We absolutely **do not care about binary size**. Our uncompromising, singular focus is on **high performance and extended features**, delivering a deeply optimized GPLv3 unconstrained toolkit that never bottlenecks your userland.

🛡️ **GPLv3:** is the platinum shield of open source software and freedom—turning code into a permanent public asset that protects builders and users from patent warfare and locked-down hardware.

💎 **Gemini AI Architect:** Designed and architected with **Gemini** as the primary AI coding agent, Omnibox introduces a pristine 3-layer architecture, human-understandable sci-fi outer space module naming, and a Clang-only Link-Time Optimization (LTO) pipeline with zero nested directory bloat.

🔥 **Omnibox** is engineered to incinerate the performance bottlenecks, macro-heavy spaghetti code, and architectural bloat of legacy multi-call binaries (**BusyBox**) through rigorous scientific engineering and uncompromising compiler synergy.

💩 **Unlike Busybox:** which remains trapped in a decades-old obsession with shaving off kilobytes at the expense of crippling every utility it touches, handing users stripped-down, feature-starved applets that break the moment you expect real Linux behavior, a rigid shell that chokes on modern scripts, and an archaic init system still clinging to brittle, sequential relics—all locked behind an outdated GPLv2-only license that leaves the door wide open for corporate Tivoization and locked-down hardware. Worse than the stagnant code itself is the dead-end culture maintaining it: a closed-off, unresponsive clique of sad, lonely developers who couldn't even muster the basic decency to reply to an multiple emails i sent to the official BusyBox mailing list, or acknowledge my genuine community work such as my GPLv2 github repo's **busybox_apt** and **busybox_pacman**. For me this is personal and pure BEEF 🥩

## 🏛️ The 3-Layer Architectural Stack

All implementation files sit **completely flat** inside the root `omnibox/` directory, while all build outputs and binaries are cleanly staged into the `_install/` directory:

| Layer | Language | Modules | Core Responsibility |
| :--- | :--- | :--- | :--- |
| **Layer 1: Metal & Kernel Floor** | **Pure C89** | `omni_core.c`<br>`omni_solaris.c`<br>`omni_orbit.c`<br>`omni_vanguard.c`<br>`omni_vector.c`<br>`omni_matrix.c`<br>`omni_*matter.c` | **PID 1 & Syscalls:** Direct Linux syscall wrappers, Upper Echelon PID 1 root initialization (`omni_solaris.c`), signal reaping (`SIGCHLD`), mounts (`omni_orbit.c`), module loading (`omni_vanguard.c`), signaling (`omni_vector.c`), and core file primitives (`omni_matrix.c`). Zero heap allocation (`malloc`-free) in PID 1. The `omni_*matter.c` modules provide base atomic capabilities. |
| **Layer 2: Core Subsystems & FFI** | **C89 / C++** | `omni_pack.c`<br>`omni_storage.c`<br>`omni_psychic.c`<br>`omni_defensive.c`<br>`omni_completion.c`<br>`omni_bridge.h`<br>`omnibox.h` | **State & Interoperability:** Core C89 subsystems handling storage, predictive path logic (`psychic`), path jailing (`defensive`), CLI autocompletion, and package payloads (`pack`), alongside the flat `extern "C"` ABI bridge connecting the C89 dispatcher to C++ subsystems, and the master header (`omnibox.h`). |
| **Layer 3: Heavy Lifters** | **Pure C++20** | `omni_nebula.cc`<br>`omni_pulsar.cc`<br>`omni_quasar.cc`<br>`omni_horizon.cc`<br>`omni_ion.cc`<br>`omni_titan.cc`<br>`omni_index.cc`<br>`omni_tui.cc` | **Complex Logic:** POSIX shell (`omniash`), multi-threaded archive streaming (`tar`), SIMD text pattern matching (`grep`), text editor (`vi`), network stack (`ping`/`httpd`/`wget`), hybrid binary autocomplete Patricia Trie, daemon supervisor (`titan`), and Terminal UI (`tui`). |

---

## 🛠️ Build & Compilation Instructions (Clang-Only Contract)

Omnibox enforces a strict **Clang-Only** build system utilizing LLVM IR unification, ThinLTO (`-flto=thin`), `-fno-semantic-interposition`, and `lld`. 

### Prerequisites
Ensure `clang`, `clang++`, and `lld` are installed on your system:
```bash
# Ubuntu / Debian / Kali Linux
sudo apt-get install -y clang lld llvm
```

### Build & Staging Commands
Navigate into the `omnibox/` directory and use the colorized master Makefile:

```bash
cd omnibox/

# 1. Build and stage binaries, shared library, and export headers into _install/
CC=clang CXX=clang++ make all

# 2. Generate standalone applet symlinks inside _install/bin/
make applets

# 3. Optional: Build static musl libc binary
CC=musl-gcc CXX="clang++ --target=x86_64-linux-musl" make all STATIC=1

# 4. Optional: Run Clang Static Analysis (scan-build)
make analyze

# 5. Optional: Run Profile-Guided Optimization (PGO) pipeline
make pgo

# Deep clean all intermediates and staging directory
make clean-all
```

### Staged Artifact Layout (`_install/`):
* `_install/bin/omnibox` — Master multi-call binary
* `_install/bin/init`, `mount`, `sh`, `tar`, `ar`, `gzip`, `xz`, `zstd`, `grep`, `vi`, `ping`, `service` — Multi-call applet symlinks
* `_install/standalone/` — Standalone applet executables (`init`, `mount`, `sh`, `tar`, `grep`, etc.)
* `_install/lib/libomnibox.so` — Reusable shared systems library
* `_install/include/omnibox.h` — Single master export header

---

## 💎 Using `libomnibox.so` in External Projects

External C and C++ developers can embed Omnibox's high-speed engine directly into their own applications by including the single master header and linking with `-lomnibox`:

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

## Philosophy & Contact

*Built with ❤️ for the GNU/Linux community. **omnibox** treats Linux utilities as building blocks rather than strict impossible things to build again. There is no reason why you can't and should when it comes to license, GPLv3 offers a chance to do things better, freedom from greedy patent people, hardware lock-down hooligans and other shenanigans...*

*Developed from years of experience with Custom Cross Linux From Scratch (CLFS), using my knowledge and intellect as an old school GNU Linux enthusiast and as a programmer.* 🧙 [michkochris@gmail.com](mailto:michkochris@gmail.com)

<img src="./docs/omni-logo-wide.svg?v=4" width="100%" alt="Omnibox" />
