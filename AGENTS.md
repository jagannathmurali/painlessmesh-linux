# painlessmesh-linux — AI Agent Guide

## Project
Linux compatibility layer for [painlessMesh](https://gitlab.com/painlessMesh/painlessMesh).
Upstream painlessMesh runs **unchanged** on Linux by replacing the Arduino/ESP platform API.

## Ownership

| Path | Status |
|---|---|
| `src/painlessMesh/` | **UPSTREAM GIT SUBMODULE — NEVER MODIFY** |
| `platform/linux/` | All Linux platform implementation |
| `platform/stubs/` | No-op stubs for OTA/FS/ESP APIs |
| `docs/compatibility-reports/` | Per-phase compatibility tracking |
| `cmake/` | CMake modules |
| Root `CMakeLists.txt` | Top-level build |

## Rules

1. **Never modify** any file inside `src/painlessMesh/`.
2. **Never copy** code from upstream into `platform/`.
3. **Never modify** `compatibility.json` manually.
4. **No new abstraction layers** — platform headers (`WiFi.h`, `AsyncTCP.h`) provide the exact symbols painlessMesh expects.
5. **Mock-first** — implement a deterministic mock backend before the real one.
6. **Characterize before implement** — document ESP32 behavior via hardware tests before writing Linux code.

## Phase Rules

- Finish current phase completely before starting the next.
- Each phase satisfies:
  1. Builds successfully
  2. All tests for that phase pass
  3. `git diff --submodule src/painlessMesh` is clean
  4. Compatibility Report updated in `docs/compatibility-reports/`

## Build

```bash
cmake -S . -B build
cd build && mingw32-make && cd ..
```

Note: Use `mingw32-make` directly on Windows (find at e.g. `C:\Qt\Tools\mingw810_64\bin\`). CMake may not be in PATH — configure manually:

```
cmake -S . -B build -G "MinGW Makefiles"
```

## Tests

```bash
ctest --test-dir build
```

## Current Phase Status

| Phase | Target | Status |
|---|---|---|
| 0A | `#include <Arduino.h>` compiles | ✅ PASS |
| 0B | `#include <painlessMesh.h>` compiles | ✅ PASS |
| 0C | `painlessMesh mesh;` links | ✅ PASS |
| 0.75 | Compile Inventory | ✅ PASS |
| 0.8 | Header Completeness | ✅ PASS |
| 0.5 | ESP Behavioral Spec | ⏳ Needs hardware |
| 1A | WiFi Scan Mock Backend | ⏳ Pending |

## Known Build Quirks

- `min`/`max` are provided via `using std::min; using std::max;` (NOT macros) to avoid conflicts with `<cmath>` TR1 headers on MinGW 8.3.
- `ARDUINO_ARCH_ESP32` is defined to unblock TaskScheduler's `_TASK_STD_FUNCTION`.
- `ARDUINOJSON_ENABLE_ARDUINO_STRING=1` enables ArduinoJson's Arduino String Reader/Writer specializations (requires `String::concat()` returning `bool`).

## Git

- Branch from `linux-next`.
- Do not commit `src/painlessMesh` submodule changes unless deliberately updating upstream.
- Do not push without explicit user instruction.

## Relevant Files
- `platform/linux/include/Arduino.h` → Core Arduino compatibility: String class, IPAddress, GPIO, timing, FreeRTOS stubs, task defines. Needs `.reserve()` added.
- `platform/linux/include/WiFi.h` → WiFiClass with all scan/STA/AP stubs. Complete.
- `platform/linux/include/AsyncTCP.h` → AsyncClient/AsyncServer with 2-arg callbacks. Complete.
- `platform/stubs/include/Update.h` → UpdateClass with `UPDATE_SIZE_UNKNOWN`, `printError(T&)`. Complete.
- `platform/stubs/include/SPIFFS.h` → SPIFFSFS + File with `print()`, `println()`. Complete.
- `platform/stubs/include/ESP.h` → ESPClass stub. Complete.
- `platform/stubs/include/LittleFS.h` → LittleFSFS stub. Complete.
- `platform/linux/src/platform.cpp` → Arduino function implementations (millis, delay, random, GPIO). Windows/POSIX conditionals.
- `platform/linux/tests/phase_0a.cpp` → `#include <Arduino.h>`, empty main. **PASSES**.
- `platform/linux/tests/phase_0b.cpp` → `#include <painlessMesh.h>`, empty main. **PASSES**.
- `platform/linux/tests/phase_0c.cpp` → `#include <painlessMesh.h>`, `painlessMesh mesh;`. **PASSES**.
- `cmake/Linux.cmake` → CMake module: painlessmesh_platform static lib, phase_0a/b/c targets, upstream source file list.
- `CMakeLists.txt` → Top-level: C++17, project name, includes `cmake/Linux.cmake`.
- `AGENTS.md` → AI agent guide: ownership, rules, build/test commands, phase rules.
- `src/painlessMesh/src/painlessmesh/base64.hpp` → Line 83: `result.reserve(...)` — requires String::reserve().
- `src/painlessMesh/src/painlessmesh/ota.hpp` → OTA implementation using Update/File/SPIFFS.
- `docs/compatibility-reports/` → Per-phase compatibility reports (to be created in Phase 0.75).
