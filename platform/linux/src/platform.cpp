#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#include <stdlib.h>
#else
#include <unistd.h>
#include <time.h>
#include <stdlib.h>
#endif

#include <Arduino.h>
#include <WiFi.h>

SerialClass Serial;
WiFiClass WiFi;

uint32_t millis() {
#ifdef _WIN32
  return GetTickCount();
#else
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
#endif
}

uint32_t micros() {
#ifdef _WIN32
  FILETIME ft;
  GetSystemTimeAsFileTime(&ft);
  uint64_t t = ft.dwLowDateTime | ((uint64_t)ft.dwHighDateTime << 32);
  return (uint32_t)((t - 116444736000000000ULL) / 10);
#else
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
#endif
}

void delay(uint32_t ms) {
#ifdef _WIN32
  Sleep(ms);
#else
  usleep(ms * 1000);
#endif
}

void delayMicroseconds(uint32_t us) {
#ifdef _WIN32
  if (us < 1000) Sleep(1);
  else Sleep(us / 1000);
#else
  usleep(us);
#endif
}

void yield() {}

void pinMode(uint8_t pin, uint8_t mode) {}
void digitalWrite(uint8_t pin, uint8_t val) {}
int digitalRead(uint8_t pin) { return 0; }
uint16_t analogRead(uint8_t pin) { return 0; }
void analogWrite(uint8_t pin, uint16_t val) {}
void analogReference(uint8_t mode) {}

long random(long max) {
  return max ? rand() % max : 0;
}
long random(long min, long max) {
  return min + random(max - min);
}
void randomSeed(uint32_t seed) { srand(seed); }

long map(long x, long in_min, long in_max, long out_min, long out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

void interrupts() {}
void noInterrupts() {}
void attachInterrupt(uint8_t pin, void (*)(void), int mode) {}
void detachInterrupt(uint8_t pin) {}
