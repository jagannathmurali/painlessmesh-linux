# Phase 1A — WiFi Scan Mock Backend

**Status**: ✅ PASS

**Date**: 2026-07-02

## Summary

Implemented a deterministic mock backend for `WiFiClass` scan functionality. The mock loads AP data from JSON fixture files, emulating the ESP32 WiFi scan state machine (`WIFI_SCAN_RUNNING` → completion).

## What was implemented

| Method | Status |
|---|---|
| `WiFi.scanNetworks()` | ✅ Sync scan, returns count immediately |
| `WiFi.scanNetworks(bool async, bool show_hidden)` | ✅ Starts async scan |
| `WiFi.scanNetworks(bool async, bool show_hidden, bool passive, uint32_t max_ms_per_chan)` | ✅ |
| `WiFi.scanNetworks(bool async, bool show_hidden, bool passive, uint32_t max_ms_per_chan, uint8_t channel)` | ✅ Full implementation |
| `WiFi.scanComplete()` | ✅ State machine: `WIFI_SCAN_RUNNING` → poll → count (50 ms simulated delay) |
| `WiFi.scanDelete()` | ✅ Resets results |
| `WiFi.SSID(int networkItem)` | ✅ |
| `WiFi.RSSI(int networkItem)` | ✅ |
| `WiFi.BSSID(int networkItem)` | ✅ Returns pointer to internal storage |
| `WiFi.BSSID(uint8_t *bssid, int networkItem)` | ✅ Copies into caller buffer |
| `WiFi.channel(int networkItem)` | ✅ |
| `WiFi.encryptionType(int networkItem)` | ✅ |

## Files created

| File | Purpose |
|---|---|
| `platform/linux/fixtures/scan_success.json` | 3 APs |
| `platform/linux/fixtures/scan_empty.json` | 0 APs |
| `platform/linux/fixtures/scan_failure.json` | Missing "ap" key → WIFI_SCAN_FAILED |
| `platform/linux/src/WiFi.cpp` | WiFiClass scan method implementations (ESP state machine) |
| `platform/linux/src/wifi_mock.cpp` | Mock backend: JSON fixture loading, internal fixture selection |
| `platform/linux/tests/main.cpp` | Shared Catch2 test runner (`CATCH_CONFIG_MAIN`) |
| `platform/linux/tests/wifi_test.h` | `pm_linux::test::ScanFixture` enum + `setScanFixture()` declaration |
| `platform/linux/tests/wifi_test.cpp` | Test helper implementation, guarded by `PMESH_TESTING` |
| `platform/linux/tests/phase_1a.cpp` | 10 test cases, 43 assertions |

## Files modified

| File | Change |
|---|---|
| `platform/linux/include/WiFi.h` | Added `ScanRecord` public struct; scan methods now out-of-line declarations; added `scanResults_`, `scanStatus_`, `scanStartMs_` private members |
| `cmake/Linux.cmake` | Added WiFi.cpp, wifi_mock.cpp to platform lib; added `FIXTURE_DIR` define; added `phase_1a` test target with `PMESH_TESTING`; added include for upstream Catch2 |
| `CMakeLists.txt` | Added `enable_testing()` |

## Architecture

```
phase_1a.exe (test)
  ↓ includes wifi_test.h, calls setScanFixture()
  ↓ links painlessmesh_platform
      ├── WiFi.h       — public API
      ├── WiFi.cpp     — ESP state machine (scanNetworks → scanComplete polling)
      └── wifi_mock.cpp — loads JSON fixtures, provides data to WiFi.cpp
                          📁 FIXTURE_DIR defined at compile time
```

`wifi_test.cpp` (test helper) is compiled only with `-DPMESH_TESTING`.

## Test coverage

| Test case | Assertions |
|---|---|
| Async scan lifecycle returns expected AP count | 2 |
| Data accessors: SSID, RSSI, BSSID, channel, encryption | 14 |
| scanDelete clears results | 3 |
| Repeated scan replaces earlier results | 4 |
| Empty scan returns zero APs | 2 |
| Scan failure returns WIFI_SCAN_FAILED | 2 |
| Scan while running returns WIFI_SCAN_FAILED | 3 |
| Out-of-bounds index returns empty/zero | 7 |
| Sync scan returns count immediately | 2 |
| scanDelete called twice is safe | 2 |

## Backend-agnostic design

Tests use only:
1. The public ESP32 WiFi API (`scanNetworks`, `scanComplete`, `scanDelete`, `SSID`, `RSSI`, etc.)
2. `pm_linux::test::setScanFixture()` — a test-only helper that controls which fixture loads

The mock backend can be replaced by real wpa_supplicant code (Phase 1B) without changing the test structure.

## Change Log

### Created files (7)

`platform/linux/fixtures/scan_success.json`
- 3 APs: "mesh-1234" (ch6, WPA2), "mesh-5678" (ch1, WPA2), "office-wifi" (ch11, WPA)
- BSSIDs use hex format `aa:bb:cc:dd:ee:01` through `03`

`platform/linux/fixtures/scan_empty.json`
- `{"ap": []}` — empty array, tests zero-AP scenarios

`platform/linux/fixtures/scan_failure.json`
- `{}` — missing "ap" key, triggers `WIFI_SCAN_FAILED`

`platform/linux/src/WiFi.cpp`
- `WiFiClass::scanNetworks()` — delegates all 4 overloads to 5-parameter version
- Async state machine: sets `scanStatus_ = WIFI_SCAN_RUNNING`, records `scanStartMs_`, returns `WIFI_SCAN_RUNNING`
- `scanComplete()` — polls simulated delay (50ms), transitions to count on completion
- `scanDelete()` — clears results, resets status
- Data accessors (`SSID`, `RSSI`, `BSSID`, `channel`, `encryptionType`) — bounds-checked access to `scanResults_` vector

`platform/linux/src/wifi_mock.cpp`
- Internal fixture selection state (`g_fixtureIndex`)
- `pm_linux::detail::mockLoadScanResults()` — loads JSON via ArduinoJson 7.4.2, parses BSSID hex strings, populates `ScanRecord` vector
- `pm_linux::detail::mockSetScanFixture(int)` — controls which fixture loads next

`platform/linux/tests/main.cpp`
- `#define CATCH_CONFIG_MAIN` — shared Catch2 v2.13.10 test runner

`platform/linux/tests/wifi_test.h` + `wifi_test.cpp`
- `pm_linux::test::ScanFixture` enum (`Success`, `Empty`, `Failure`)
- `pm_linux::test::setScanFixture()` — test-only helper, guarded by `PMESH_TESTING`
- Implementation delegates to `pm_linux::detail::mockSetScanFixture()`

`platform/linux/tests/phase_1a.cpp`
- 10 test cases, 43 assertions (see Test coverage table)

### Modified files (3)

`platform/linux/include/WiFi.h`
- Added public `ScanRecord` struct (`ssid`, `bssid[6]`, `rssi`, `channel`, `encryption`)
- Scan methods (`scanNetworks`, `scanComplete`, `scanDelete`, `SSID(int)`, `RSSI`, `BSSID`, `channel`, `encryptionType`) changed from inline stubs to out-of-line declarations
- Added private members: `std::vector<ScanRecord> scanResults_`, `int16_t scanStatus_`, `uint32_t scanStartMs_`
- Added `#include <cstring>`, `<string>`, `<vector>`

`cmake/Linux.cmake`
- Added `WiFi.cpp`, `wifi_mock.cpp` to `painlessmesh_platform` sources
- Added `target_compile_definitions(painlessmesh_platform PRIVATE FIXTURE_DIR=...)`
- Added `phase_1a` test target (main.cpp + phase_1a.cpp + wifi_test.cpp)
- Added `target_include_directories(phase_1a PRIVATE ${UPSTREAM_TEST_DIR}/include)` for Catch2
- Added `target_compile_definitions(phase_1a PRIVATE PMESH_TESTING)`
- Added `add_test()` registration for all executable test targets

`CMakeLists.txt`
- Added `enable_testing()` — enables CTest discovery

## Pre-existing issues (not introduced by Phase 1A)

- **phase_0c** crashes with heap corruption (`Exit code 0xc0000374`) — likely in upstream `painlessMeshSTA.cpp`
