# painlessmesh-linux — Design

## Principles

- **`src/` is read-only.** The upstream painlessMesh source tree is treated as immutable. No file under `src/` may be modified, patched, or replaced.

- **Linux implementation lives entirely outside `src/`.** All Linux platform support, including Arduino/ESP runtime compatibility, resides under `platform/`. Platform-specific examples and tests live under `examples/linux/` and `test/linux/`.

- **Upstream painlessMesh remains authoritative.** This project does not fork painlessMesh. It provides a Linux compatibility layer so that painlessMesh can be built and run on Linux hosts.

- **Every release is pinned to one upstream version.** Each release branch in this repository corresponds to exactly one upstream painlessMesh release tag. The Linux platform version mirrors the upstream version with a `-linux.N` suffix.

## Repository Structure

```
.
├── docs/                  # Design docs, compatibility contract, version matrix
│   ├── DESIGN.md
│   ├── CompatibilityContract.md
│   └── COMPATIBILITY.md
├── examples/linux/        # Linux-specific examples
├── platform/
│   ├── linux/             # Linux platform implementation
│   └── stubs/             # Arduino/ESP API stubs for Linux
├── src/                   # Upstream painlessMesh (frozen, read-only)
├── test/linux/            # Linux-specific tests
└── (upstream files)       # README, LICENSE, CMakeLists.txt, etc.
```

## Versioning

- Each `linux-next` branch tracks a single upstream release.
- Linux platform releases are tagged `v<upstream-version>-linux.<N>`.
- When a new upstream version is adopted, a new release branch is created from the new tag, and work continues on a new `linux-next`.
