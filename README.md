<h1 align="center">Host-FP</h1>

<p align="center">
  Cross-platform host fingerprinting and system introspection, written in C and Rust.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C-17-00599C?logo=c" alt="C17">
  <img src="https://img.shields.io/badge/Rust-planned-orange?logo=rust" alt="Rust planned">
  <img src="https://img.shields.io/badge/status-in%20development-yellow" alt="Status">
  <img src="https://img.shields.io/badge/license-Apache%202.0-blue" alt="License">
  <img src="https://img.shields.io/badge/PRs-welcome-brightgreen" alt="PRs welcome">
</p>

---

Host-FP is a lightweight tool that collects, analyzes, and compares information about a machine across operating systems. It helps security researchers, sysadmins, and developers understand their system environment, hardware characteristics, and what information their host exposes, all without disabling any built-in OS protections.

> ⚠️ **Status:** early development. The CLI, output format, and APIs will change.

## Table of Contents

- [Features](#features)
- [Use Cases](#use-cases)
- [Supported Platforms](#supported-platforms)
- [Getting Started](#getting-started)
- [Usage](#usage)
- [Project Structure](#project-structure)
- [Roadmap](#roadmap)
- [Security and Privacy](#security-and-privacy)
- [Contributing](#contributing)
- [Disclaimer](#disclaimer)
- [License](#license)

## Features

- **OS identification:** name, version, kernel, and build details.
- **Hardware profiling:** CPU, memory, and storage.
- **Local device fingerprinting:** a stable, comparable identity for a host.
- **Snapshots and diffs:** capture system state and compare it over time or across machines.
- **JSON reports:** machine-readable output for scripting and pipelines.
- **Exposure assessment:** see what a host reveals about itself.

## Use Cases

- System and hardware inventory
- Configuration auditing
- Device fingerprint analysis
- Endpoint security validation
- Digital forensics and OS internals research

## Supported Platforms

| Platform | Architecture   | Status         |
|----------|----------------|----------------|
| Linux    | x86-64         | In development |
| Linux    | ARM64          | Planned        |
| Windows  | x86-64 / ARM64 | Planned        |
| macOS    | x86-64 / ARM64 | Planned        |

## Getting Started

### Requirements

- C17-compatible compiler (GCC or Clang)
- CMake
- Ninja (optional, but recommended)
- Git
- Rust and Cargo (optional for now, needed for future analysis components)

### Build from source

Prebuilt binaries are not available yet.

```bash
git clone https://github.com/Adibayuluthfiansyah/host-fp.git
cd host-fp
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

Run the collector:

```bash
./build/collector/host-fp
```

## Usage

The CLI is under development. Planned interface (subject to change):

```bash
host-fp scan                    # collect system information
host-fp scan --json > a.json    # export a JSON report
host-fp diff a.json b.json      # compare two snapshots
```

Example output (illustrative):

```json
{
  "os": { "name": "Linux", "kernel": "6.x", "arch": "x86_64" },
  "cpu": { "model": "...", "cores": 8 },
  "memory": { "total_mb": 16384 },
  "fingerprint": "..."
}
```

## Roadmap

- [ ] Linux x86-64 collectors (OS, CPU, memory, storage)
- [ ] JSON report output
- [ ] Snapshot and diff
- [ ] Exposure assessment
- [ ] Linux ARM64
- [ ] Windows and macOS support
- [ ] Rust analysis components

## Security and Privacy

- Runs locally and does **not** require elevated privileges by default.
- Collected data stays on your machine; nothing is sent anywhere.
- Does not disable or bypass any OS security protections.

Found a vulnerability? Please report it privately via GitHub Security Advisories instead of opening a public issue.

## Contributing

Contributions are welcome: bug reports, feature requests, discussions, and pull requests.

1. Fork the repo and create a feature branch.
2. Make your changes and make sure the project builds.
3. Open a pull request describing what and why.

A `CONTRIBUTING.md` with detailed guidelines is coming soon.

## Disclaimer

Host-FP is intended for education, authorized security research, and system administration. Only use it on systems you own or have explicit permission to assess. The authors are not responsible for misuse.

## License

Copyright 2026 Adibayu Luthfiansyah

Licensed under the [Apache License 2.0](LICENSE).
