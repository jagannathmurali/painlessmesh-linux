# painlessmesh-linux

Linux platform compatibility layer for [painlessMesh](https://gitlab.com/painlessMesh/painlessMesh).

**This repository is NOT a fork.**

## Overview

painlessMesh was designed for ESP8266/ESP32 (Arduino framework). This project provides the platform support needed to build and run painlessMesh on Linux hosts.

- The upstream painlessMesh library is included as an **unmodified Git submodule** at `src/painlessMesh/`.
- All Linux platform implementation belongs exclusively in `platform/linux/`.
- This repository owns only: platform support, documentation, Linux-specific examples, and Linux-specific tests.

## Repository Structure

```
.
├── src/
│   ├── README.md
│   └── painlessMesh/          <-- Git submodule @ v1.5.7
├── platform/
│   ├── linux/                 Linux platform implementation
│   └── stubs/                 Arduino/ESP API stubs for Linux
├── examples/
│   └── linux/                 Linux-specific examples
├── tests/
│   └── linux/                 Linux-specific tests
├── docs/
│   ├── DESIGN.md
│   ├── CompatibilityContract.md
│   ├── COMPATIBILITY.md
│   └── behavioral-spec/
├── compatibility.json         Machine-readable version matrix
└── README.md
```

## Upstream

The upstream painlessMesh project lives at:

https://gitlab.com/painlessMesh/painlessMesh

Its examples, tests, and documentation remain available under `src/painlessMesh/`.

## Versioning

This project uses independent versioning (`v0.1.0`, `v0.2.0`, ...). Each release is compatible with a specific upstream painlessMesh version documented in `compatibility.json` and `docs/COMPATIBILITY.md`.
