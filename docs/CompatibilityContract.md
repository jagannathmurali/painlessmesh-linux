# Compatibility Contract

painlessMesh was designed for Arduino/ESP-based platforms (ESP8266, ESP32). It depends on a well-defined set of platform APIs for networking, timers, task scheduling, and serial I/O.

This project implements the Arduino/ESP runtime contract on Linux so that painlessMesh can be compiled and tested without hardware dependencies.

## Expected Platform Interface

The following Arduino/ESP APIs are required by painlessMesh and must be implemented under `platform/stubs/` or `platform/linux/`:

| Category       | Header/Module           | Key APIs                                               |
|----------------|-------------------------|--------------------------------------------------------|
| WiFi           | `src/arduino/wifi.hpp`  | WiFi mode, scan, connect, disconnect, event handling   |
| TCP            | `src/boost/asynctcp.hpp`| Async TCP client/server, connect, read, write          |
| TaskScheduler  | external dependency     | Task creation, scheduling, delay                       |
| Serial         | `HardwareSerial`        | `print`, `println`, `printf`                           |
| Timing         | `millis()`, `micros()`  | Time-keeping                                           |
| Random         | `random()`, `randomSeed`| Pseudo-random number generation                        |
| String         | `WString`               | Arduino String class                                   |
| IP addressing  | `WiFiUDP`, `IPAddress`  | UDP sockets, address manipulation                      |

## Implementation Strategy

1. **Stubs (`platform/stubs/`)** — Provide minimal no-op or thin-wrapper implementations for APIs that are not performance-critical or that are only needed for link satisfaction.

2. **Linux native (`platform/linux/`)** — Provide full native Linux implementations using POSIX sockets, libc, and standard system facilities for APIs where correct behaviour is required (TCP, timers, scheduling).

## Contract

- Any compilation unit from `src/` must be compilable against the platform layer without modification.
- The platform layer MUST NOT alter any upstream source file.
- Adding a new platform capability MUST NOT require changes to `src/`.
