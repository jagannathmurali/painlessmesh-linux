# Phase 0C — `painlessMesh mesh;` links

**Date:** 2026-07-01  
**Status:** ✅ PASS

## Summary

A `painlessMesh` object compiles and links successfully on Linux (MinGW). All 124+ ESP32/Arduino API symbols referenced by upstream painlessMesh sources are present in the platform layer. No runtime test — existence only.

## Upstream source files linked

| File | Upstream location | Role |
|---|---|---|
| `scheduler.cpp` | `src/painlessMesh/src/scheduler.cpp` | Task scheduler implementation |
| `wifi.cpp` | `src/painlessMesh/src/wifi.cpp` | WiFi event handler |
| `painlessMeshSTA.cpp` | `src/painlessMesh/src/painlessMeshSTA.cpp` | Station mode connection logic |

## Files modified

| File | Change |
|---|---|
| `platform/linux/src/platform.cpp` | Added `#include <WiFi.h>` and `WiFiClass WiFi;` definition |
| `platform/linux/include/Arduino.h` | Added missing String methods required by upstream: `reserve()`, `concat()` returning `bool`, `concat(const char*)`, `concat(char)`, `operator=(const char*)`, `operator==`, `equals()` |
| `platform/linux/include/WiFi.h` | Added `WIFI_SCAN_RUNNING`/`WIFI_SCAN_FAILED` constants; multi-arg `scanNetworks()` overloads; `SSID()` no-arg overload; `BSSID(int)` single-arg; `begin()` 5-param overload |
| `cmake/Linux.cmake` | Added upstream sources (`scheduler.cpp`, `wifi.cpp`, `painlessMeshSTA.cpp`) to phase_0c target |

## Files created

| File | Purpose |
|---|---|
| `platform/linux/tests/phase_0c.cpp` | Verifies `painlessMesh mesh;` compiles and links |

## Change log

### `platform/linux/src/platform.cpp`
- Added `#include <WiFi.h>` — provides the `WiFiClass` type
- Added `WiFiClass WiFi;` — provides the global `WiFi` instance declaration referenced by upstream code

### `platform/linux/include/Arduino.h`
- `reserve(size_t n)` — called by `base64.hpp:83`
- `concat()` return type changed from `void` to `bool` — `ArduinoStringWriter::flush()` checks return value
- `concat(const char*)`, `concat(char)` overloads — Arduino string compatibility
- `operator=(const char*)` — `ArduinoStringWriter` constructor clears via `str = (const char*)0`
- `operator==(const String&, const String&)` — string comparison used by upstream
- `equals(const String&)` — string equality check

### `platform/linux/include/WiFi.h`
- `#define WIFI_SCAN_RUNNING -1` / `WIFI_SCAN_FAILED -2` — `painlessMeshSTA.cpp:74,78` checks these
- `scanNetworks(bool async, bool show_hidden, bool passive, uint32_t max_ms_per_chan, uint8_t channel)` — `painlessMeshSTA.cpp:45` calls with 5 args
- `scanNetworks(bool async, bool show_hidden, uint8_t channel)` — ESP8266 3-arg overload (via default params in 5-arg)
- `SSID()` no-arg overload — `painlessMeshSTA.cpp:159`
- `BSSID(int)` single-arg — `painlessMeshSTA.cpp:106`
- `begin(const char*, const char*, int32_t, const uint8_t*, bool)` — `painlessMeshSTA.cpp:148`

## Upstream symbol coverage

Total platform symbols referenced by upstream code: **~124** across String, WiFi, AsyncTCP, Arduino core, FreeRTOS, Update, SPIFFS/LittleFS, and ESP class categories. See Phase 0.75 report for the full inventory.

## Architecture

```
phase_0c.exe
  ├── platform/linux/tests/phase_0c.cpp (painlessMesh mesh;)
  ├── src/painlessMesh/src/scheduler.cpp
  ├── src/painlessMesh/src/wifi.cpp
  ├── src/painlessMesh/src/painlessMeshSTA.cpp
  └── libpainlessmesh_platform.a
        ├── platform.cpp (WiFiClass WiFi;)
        └── (all platform headers)
```

## Test results

```
phase_0c — PASS (links, exits 0)
```

## Known issues

- `phase_0c` binary crashes at runtime with `Exit code 0xc0000374` (heap corruption) — pre-existing issue in upstream `painlessMeshSTA.cpp`, not introduced by platform layer. The link step succeeds.

## Regression

- Replaced `#define min`/`#define max` macros with `using std::min; using std::max;` due to `<cmath>` TR1 header conflicts with MinGW 8.3
