# Phase 0A — `#include <Arduino.h>` compiles

**Date:** 2026-07-01  
**Status:** ✅ PASS

## Summary

The foundational phase of the Linux compatibility layer. `Arduino.h` compiles on Linux (MinGW) and provides the core Arduino runtime types and functions that painlessMesh depends on.

## What was implemented

| Category | Symbols | Status |
|---|---|---|
| **String class** | Default ctor, `c_str()`, `length()`, `concat()` (returns `bool`), `reserve()`, `remove()`, `toCharArray()`, `operator+=`, `operator[]`, `equals()`, `operator==`, `operator=(const char*)`, `operator std::string()` | ✅ |
| **IPAddress** | Full class with 4-byte storage, `operator String()`, array subscript | ✅ |
| **Timing** | `millis()`, `micros()`, `delay()`, `delayMicroseconds()` | ✅ |
| **Random** | `random(long, long)`, `randomSeed()` | ✅ |
| **Math** | `map()`, `using std::min; using std::max;` | ✅ |
| **Serial** | `Serial.print()`, `Serial.println()`, `__FlashStringHelper`, `F()` macro | ✅ |
| **GPIO** | `pinMode()`, `digitalWrite()`, `digitalRead()` | ✅ (stubs) |
| **FreeRTOS** | `SemaphoreHandle_t`, `xSemaphoreCreateMutex()`, `xSemaphoreTake()`, `xSemaphoreGive()`, `pdTRUE` | ✅ (stubs) |
| **Macros** | `ICACHE_FLASH_ATTR`, `ARDUINO_ARCH_ESP32`, `ARDUINOJSON_ENABLE_ARDUINO_STRING=1`, `ARDUINOJSON_ENABLE_PROGMEM=0` | ✅ |

## Files created

| File | Purpose |
|---|---|
| `platform/linux/include/Arduino.h` | Core Arduino compatibility: String, IPAddress, timing, GPIO, FreeRTOS stubs, task defines, `using std::min/max` |
| `platform/linux/src/platform.cpp` | `millis()`, `micros()`, `delay()`, `random()`, `map()`, `WiFiClass WiFi;` global |
| `platform/linux/tests/phase_0a.cpp` | Verifies `#include <Arduino.h>` compiles with empty `main()` |
| `cmake/Linux.cmake` | CMake module: `painlessmesh_platform` static lib, phase_0a target |
| `CMakeLists.txt` | Top-level: C++17, project name, includes `cmake/Linux.cmake` |
| `.gitignore` | Build artifacts excluded |
| `compatibility.json` | Project metadata |

## Change log

### `platform/linux/include/Arduino.h` (initial creation)
- Custom `String` class with full Arduino-compatible API (constructors, `c_str()`, `length()`, `concat()`, `reserve()`, `remove()`, `toCharArray()`, operators)
- `IPAddress` class with dotted-decimal string conversion
- `HardwareSerial` stub (`Serial` global)
- `__FlashStringHelper` type and `F()` macro for flash-string emulation
- Timing functions: `millis()`, `micros()`, `delay()`, `delayMicroseconds()`
- `random()`, `randomSeed()`, `map()`
- GPIO stubs: `pinMode()`, `digitalWrite()`, `digitalRead()`
- FreeRTOS stubs: `SemaphoreHandle_t`, `xSemaphoreCreateMutex()`
- `using std::min; using std::max;` in global namespace (not `#define` macros)
- `#define ARDUINO_ARCH_ESP32 1` for TaskScheduler `_TASK_STD_FUNCTION`
- `#define ARDUINOJSON_ENABLE_ARDUINO_STRING 1`
- `#define ARDUINOJSON_ENABLE_PROGMEM 0`

### `platform/linux/src/platform.cpp` (initial creation)
- Windows/POSIX conditional `#include <windows.h>` / `#include <unistd.h>`
- `millis()` using `QueryPerformanceCounter` on Windows, `clock_gettime` on POSIX
- `micros()` using `QueryPerformanceCounter` on Windows, `clock_gettime` on POSIX
- `delay()` using `Sleep` on Windows, `usleep` on POSIX
- `random()` with `long` overload (uses `std::mt19937`)
- `map()` Arduino-compatible value remapping

### `cmake/Linux.cmake` (initial creation)
- `painlessmesh_platform` static library target
- Include path ordering: `BEFORE PUBLIC platform/linux/include`, `BEFORE PUBLIC platform/stubs/include` → `PUBLIC upstream/src` + ArduinoJson + TaskScheduler
- Phase 0A test target (links platform lib)

### `CMakeLists.txt` (initial creation)
- `cmake_minimum_required(VERSION 3.16)`
- C++17 standard
- `CMAKE_RUNTIME_OUTPUT_DIRECTORY` set to `${CMAKE_BINARY_DIR}/bin`
- Includes `cmake/Linux.cmake`

## Architecture

```
phase_0a.exe
  └── #include <Arduino.h>
        └── platform/linux/include/Arduino.h
              ├── Standard C++ headers (<string>, <cstdint>, etc.)
              └── platform/linux/src/platform.cpp (linked via painlessmesh_platform)
```

## Test results

```
phase_0a  — PASS (0.01s)
```

## Known quirks

| Quirk | Description |
|---|---|
| `min`/`max` via `using` not `#define` | `using std::min; using std::max;` avoids `<cmath>` TR1 conflict on MinGW 8.3 |
| `ARDUINO_ARCH_ESP32` defined | Unblocks `_TASK_STD_FUNCTION` in TaskScheduler |
| `String::concat()` returns `bool` | ArduinoJson Writer checks return value; always returns `true` |
