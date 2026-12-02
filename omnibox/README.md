<h1>
  <img src="./omnibox_icon.svg" width="30" style="vertical-align: middle;">
  omnibox
</h1>

---

[![libc: musl](https://img.shields.io/badge/Libc-musl-blue.svg)](https://musl.libc.org/)
[![Standard: C89 / C90](https://img.shields.io/badge/Standard-C89%20%2F%20C90-blue.svg)](https://en.wikipedia.org/wiki/ANSI_C)
[![Language: C](https://img.shields.io/badge/Language-C-blue.svg)](https://github.com/michkochris/omnibox)
[![FFI: C++](https://img.shields.io/badge/FFI-C%2B%2B-blue.svg)](https://isocpp.org/)
[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)

**omnibox** is truly an absolute tooling/rescue multi-call binary and core utilities suite for embedded ecosystems.

- ⚡ **Benefit:** `omnibox` provides a complete minimal root filesystem toolkit in a single static binary, ensuring critical rescue operations are always available.
- 💀 **Downside:** In a rescue operation, running raw command utilities has no guardrails and can intentionally or accidentally modify the rest of the filesystem if misused.

🌀 **busybox & coreutils Compatibility:** To use `omnibox` alongside existing utilities, you can symlink the multi-call dispatcher to standard command names so it functions as a direct drop-in replacement.

🛡️ *GPLv3 is the platinum shield of open source software and freedom—turning code into a permanent public asset that protects builders and users from patent warfare and locked-down hardware.*

💎 **omnibox core-utils: GPLv3 Clean-room implementations of utilities:**  
  cat | cp | mv | rm | mkdir | touch | dd | kill | killall | nice | ionice | tar | ar | cpio | gzip | xz | grep | vi | less | ping | wget | httpd

*Read the [omnibox source directory](README.md) for full module and multi-call rescue documentation.*

**omnibox** was never conceived to simply compete with `busybox` or `coreutils`; it was engineered from the very foundation to surpass them across every dimension. Originally envisioned as an uncompromising, high-grade computer science project built to meet the rigorous software reliability standards of NASA or similar mission-critical organizations, **omnibox** is engineered specifically for **embedded systems and rescue environments** to deliver bare-metal command execution with lightning-fast binary speed and zero bloat.

**omnibox** is a high-performance hybrid C89/C++ multi-call binary engineered for **embedded systems**. Treating the entire userland space as a universal execution plane, **omnibox** enables developers to unearth and deploy utilities—affectionately referred to as `omni` concepts—with extreme speed and precision. Built around a robust dual-tier workflow, you use the full **Extended C++ omnibox** components on your host computer or embedded system to stage, parse, and execute high-level tasks. Once deployed to the destination device, everything is managed by the ultra-compact **Minimal C89 omnibox**—a tiny **zero-dependency static binary** providing low-level core utilities and init dispatching comparable to `busybox`.

**omni_nebula** is a companion interactive POSIX shell and execution engine for the extended C++ version of **omnibox**. Serving as the primary user interface, **omni_nebula** parses and executes standard shell scripts and commands natively.

*Kobold Says "You no take candle!"*

🕯️ **[Read the Architectural Text Maps](more_detailed_omnibox_map.txt)** for comprehensive step-by-step usage and structural workflows.

---

## 🧙 Contributions & The Wizard's Badge

**omnibox** is built on the shoulders of giants and the dedication of passionate open-source engineers. Contributions to **omnibox** are governed by a tradition of profound respect and recognition:

- **🧙 The Wizard's Badge of Honor:** Any worthy developer, maintenance person, or key contributor who leaves their mark on **omnibox** has their email proudly listed on the wizard emoji (`🧙`) line. The wizard emoji is a badge of honor that you earn—a precious, invaluable stamp of approval recognizing true craftsmanship and dedication to the project.
- **💎 Preferred AI Coding Agent:** **Gemini** is recognized as the preferred AI coding agent and co-pilot for **omnibox**, assisting in low-level C89/C++ architectural engineering, optimization, and codebase maintenance.
- **🪦 In Memoriam & Dedication:** Any worthy developer, maintainer, or contributor who passes away shall be forever remembered and included in our In Memoriam & Dedication section.

> [!NOTE]
> **Production Stability & Vision:** **omnibox** is declared **Stable** and battle-tested across Linux distributions for deploying standard core utilities to root or alternate install locations. Ongoing refinements focus on perfecting the POSIX shell. Meanwhile, the C++ modules need more attention when real life permits: the vision is to eventually extend it via `omni_titan` so it could act as a full init and service daemon supervisor (similar to systemd or runit). Building that out properly takes immense time and a Custom Linux From Scratch (CLFS) based environment—which I wish I had endless time for, but real life gets in the way!

> [!NOTE]
> **busybox "Quantum Entanglement" (Native):** **omnibox** maintains native, real-time compatibility with standard **busybox** symlink formats. Installing or updating symlinks directly maps to the `omni_core` dispatcher with full POSIX compliance, guaranteeing that system scripts remain 100% harmonized.

> [!NOTE]
> **coreutils Interoperability (Conditional):** **omnibox** offers high conditional interoperability alongside **coreutils**. Because `coreutils` maintains its own standalone binaries, coexisting workflows are supported, though you must carefully manage your `$PATH` and symlink priorities.

---

## Architectural Separation & Toolchain Overview

The system is structured into two clear, distinct tiers to address distinct operational domains:

```text
[ User / Shell Layer ]
│
├───> [ 1. Low-Level omnibox (C89 Core) ] ──────> System Utils, Init (PID 1), Mounts, Process Control
│
└───> [ 2. High-Level omnibox (C++ FFI) ] ──────> POSIX Shell, Archives, Text Matching (SIMD), Network
```

### Definitive Tier Separation

- **1. Low-Level omnibox (C89 Minimal Core):** Engineered in strict ISO C89/C90 with zero external dependencies beyond `libc` (`glibc` or `musl`). It manages low-level operations—PID 1 initialization (`omni_solaris`), kernel module loading (`omni_vanguard`), process control (`omni_vector`), file operations (`omni_matrix`), and root mounts (`omni_orbit`). Ideal for resource-constrained targets like initramfs, embedded hardware, and recovery media.
- **2. High-Level omnibox (Extended C++ FFI):** Built as an extended C++ layer (C++20) connected via a C FFI bridge (`omni_bridge.h`). It provides high-level utilities—interactive POSIX shell (`omni_nebula`), archive orchestration (`omni_pulsar`), high-speed text search (`omni_quasar`), text editing (`omni_horizon`), networking (`omni_ion`), and service supervision (`omni_titan`).

### Architectural Comparison Matrix

| Feature | Low-Level omnibox (C89) | High-Level omnibox (C++ FFI) |
| :--- | :--- | :--- |
| **Primary Role** | PID 1, Process Control, VFS Mounts, Core Utils | Interactive Shell, Networking, Text Processing |
| **Language Standard** | ISO C89 / C90 (ANSI C) | ISO C89 + C++20 (FFI Bridge) |
| **Dependencies** | `libc` only (`musl` or `glibc`) | `libc`, C++ Standard Library |
| **Core Modules** | `core`, `solaris`, `orbit`, `vanguard`, `vector`, `matrix` | `nebula`, `pulsar`, `quasar`, `horizon`, `ion`, `titan` |
| **Target Environments** | initramfs, CLFS, recovery media | Embedded systems, rescue shells, containers |

---

## The omnibox Difference

Starting from its lowest C89 core up to the C++ FFI layer, **omnibox** is engineered with a series of deliberate architectural design choices that distinguish it from traditional tools like busybox:

> 🎩 **Dive Deeper into the Architecture:** For a complete technical deep-dive into the sci-fi themed module structure and FFI mechanics, read the source directory documentation.

- **Unified C89 Core Dispatcher (`omni_core.c`):** Employs a custom prime hash router as a multi-call binary dispatcher (`argv[0]`), ensuring zero-overhead mapping to the correct internal function.
- **Clean FFI Boundary (`omni_bridge.h`):** Completely separates pure C89 critical operations from C++20 heavy lifters, maintaining an unbreakable ABI bridge.
- **PID 1 Echelon Engine (`omni_solaris.c`):** Serves as a pure root init system, signal reaper, and boot runlevel orchestrator built specifically for bare-metal isolation.
- **Modular Sci-Fi Architecture:** Every utility and component is encapsulated in a dedicated module modeled after outer space concepts (Nebula, Pulsar, Quasar, Horizon, Ion, Titan), providing strict boundaries and mental models.

> <img src="./omnibox_icon.svg" width="28" style="vertical-align: middle;"> **Psychic Autocomplete Engine (`omni_index.cc`):** Leverages a pre-compiled binary Patricia Trie to deliver instant, zero-allocation autocomplete suggestions natively in the shell.

---

## Host System Requirements & Dependency Mapping

**omnibox** can be compiled on virtually any Linux distribution. Ensure the following host packages are installed:

### Manual Dependency Package Mapping / Custom Linux Distributions
For users on non-Debian distributions (Fedora, Arch, Alpine, Void, Gentoo, or custom distros), install the equivalent packages using your system's package manager:

| Requirement Category | Debian / Ubuntu / Kali | Fedora / RHEL | Arch Linux / Manjaro | Alpine Linux |
| :--- | :--- | :--- | :--- | :--- |
| **C/C++ Compiler & Make** | `build-essential` | `gcc`, `gcc-c++`, `make` | `base-devel` | `build-base` |

> 💡 **Standalone & Independent Architecture:** **omnibox** is a 100% self-contained binary featuring native command execution and utility provision. It does **not** require external commands to be pre-installed on the host machine to run its internal applets.

## Installation & Build Instructions

> [!NOTE]
> **Source Directory Navigation:** Before executing configuration, build, or installation commands, navigate into the source code directory:
> ```bash
> cd omnibox
> ```

### 1. Custom Compiler Selection
Select your preferred C and C++ compiler environment variables before running build targets:

```bash
# Select custom compiler (e.g., Clang)
export CC=clang
export CXX=clang++
```

### 2. Developer Clean Reset
To perform a complete workspace purge and clean artifacts:

```bash
# Clean build artifacts
make clean
```

### 3. Embedded Minimal Installation
Compile the ultra-compact, zero-dependency ISO C89 core and C++ FFI suite:

```bash
# Build omnibox
make
```

---

## Workspace Directory Hierarchy (`omnibox/`)

```text
omnibox/
├── Makefile                      # Build system orchestration
├── omnibox.h                     # Global header
├── omni_core.c                   # argv[0] multi-call binary dispatcher
├── omni_bridge.h                 # Clean extern "C" ABI bridge
├── omni_solaris.c                # PID 1 Upper Echelon root init
├── omni_orbit.c                  # Filesystem mount wrappers
├── omni_vanguard.c               # Kernel module loading
├── omni_vector.c                 # Process control and signaling
├── omni_matrix.c                 # Core file operations
├── omni_nebula.cc                # Interactive POSIX shell
├── omni_pulsar.cc                # Archive orchestration
├── omni_quasar.cc                # High-speed text matching
├── omni_horizon.cc               # Lightweight text editor
├── omni_ion.cc                   # Network configuration
├── omni_index.cc                 # Binary Patricia Trie engine
└── omni_titan.cc                 # Service dependency graph
```

---

## 📖 CLI Usage & Command Reference

### ⚡ omnibox (Multi-Call Binary)

```text
Usage:
  omnibox <applet> [OPTIONS] [ARGUMENTS]
  or
  <applet> [OPTIONS] [ARGUMENTS] (when symlinked)

Tier 1 Core Applets (C89):
  init, solaris                           PID 1 Upper Echelon root init and boot runlevels.
  mount, umount, pivot_root               Filesystem mounts and virtual filesystem wrappers.
  insmod, rmmod, modprobe                 Kernel module loading and dependency resolution.
  kill, killall, nice, ionice             Process control and signaling.
  cat, cp, mv, rm, mkdir, touch, dd       Core file operations.

Tier 2 Heavy Applets (C++):
  sh, nebula                              Interactive POSIX shell and execution engine.
  tar, ar, cpio, gzip, xz                 Archive and compression orchestration.
  grep, quasar                            High-speed text pattern matching and search engine.
  vi, less, horizon                       Lightweight text editor and file pager.
  ping, httpd, wget, ion                  Network configuration and fetching.
  titan                                   Service dependency graph and daemon supervisor.
```

---

## Documentation & References

- 🎩 [more_detailed_omnibox_map.txt](more_detailed_omnibox_map.txt): Detailed architectural design choices and performance engineering.
- 💻 [omnibox_logic.txt](omnibox_logic.txt): Execution logic and module interaction.

---

## Philosophy & Contact

*Built with ❤️ for the GNU/Linux community. **omnibox** treats core utilities as cohesive modules, allowing power users to build and deploy embedded toolkits exactly as they wish.*

Developed from years of experience with Custom Cross Linux From Scratch (CLFS), **omnibox** views shell utilities as a unified ecosystem. This tool empowers you to bootstrap and rescue systems safely and efficiently.

<p align="left">
  <img src="./omnibox_icon.svg" width="300" alt="omnibox Logo">
</p>

🧙 [michkochris@gmail.com](mailto:michkochris@gmail.com) | [omnibox@gmail.com](mailto:omnibox@gmail.com)

---

### 🪦 In Memoriam & Dedication: Ian Murdock (1973–2015)
*Founder of the Debian Project. Without his vision, leadership, and the enduring standards he established, the Linux ecosystem—and tools like **omnibox** built upon it—would not exist. Rest in peace, Ian.*