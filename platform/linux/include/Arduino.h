#ifndef _PAINLESSMESH_LINUX_ARDUINO_H_
#define _PAINLESSMESH_LINUX_ARDUINO_H_

#include <cstdint>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <string>
#include <functional>
#include <algorithm>
using std::min;
using std::max;

#define ESP32 1
#define ARDUINO_ARCH_ESP32 1
#define ICACHE_FLASH_ATTR

#define ARDUINOJSON_ENABLE_ARDUINO_STRING 1
#define ARDUINOJSON_ENABLE_PROGMEM 0

#define _TASK_PRIORITY
#define _TASK_STD_FUNCTION



typedef unsigned int uint;

class String {
 public:
  String() {}
  String(const std::string &s) : s_(s) {}
  String(const char *s) : s_(s ? s : "") {}
  String(char c) : s_(1, c) {}
  String(int v) : s_(std::to_string(v)) {}
  String(unsigned int v) : s_(std::to_string(v)) {}
  String(long v) : s_(std::to_string(v)) {}
  String(unsigned long v) : s_(std::to_string(v)) {}
  String(long long v) : s_(std::to_string(v)) {}
  String(unsigned long long v) : s_(std::to_string(v)) {}
  String(float v, int decimalPlaces = 6)
      : s_(std::to_string(v)) {}
  String(double v, int decimalPlaces = 6)
      : s_(std::to_string(v)) {}

  size_t length() const { return s_.length(); }
  const char *c_str() const { return s_.c_str(); }

  bool equals(const String &other) const { return s_ == other.s_; }
  bool equals(const char *other) const {
    return s_ == (other ? other : "");
  }
  bool equalsIgnoreCase(const String &other) const {
    return s_.size() == other.s_.size() &&
           std::equal(s_.begin(), s_.end(), other.s_.begin(),
                      [](char a, char b) { return tolower(a) == tolower(b); });
  }
  bool startsWith(const String &prefix) const {
    return s_.substr(0, prefix.s_.size()) == prefix.s_;
  }
  bool endsWith(const String &suffix) const {
    return s_.size() >= suffix.s_.size() &&
           s_.substr(s_.size() - suffix.s_.size()) == suffix.s_;
  }

  bool concat(const String &other) { s_ += other.s_; return true; }
  bool concat(const char *c) { s_ += c; return true; }
  bool concat(char c) { s_ += c; return true; }
  String &operator+=(const String &other) {
    s_ += other.s_;
    return *this;
  }

  void remove(size_t pos, size_t len) { s_.erase(pos, len); }
  void toCharArray(char *buf, size_t len) const {
    s_.copy(buf, len - 1);
    buf[len - 1] = '\0';
  }

  void reserve(size_t n) { s_.reserve(n); }
  String &operator=(const char *s) { s_ = s ? s : ""; return *this; }

  bool operator==(const String &other) const { return s_ == other.s_; }
  bool operator!=(const String &other) const { return s_ != other.s_; }
  bool operator<(const String &other) const { return s_ < other.s_; }
  bool operator>(const String &other) const { return s_ > other.s_; }

  String operator+(const String &other) const {
    String r(*this);
    r.s_ += other.s_;
    return r;
  }

  char operator[](size_t i) const { return s_[i]; }
  char &operator[](size_t i) { return s_[i]; }

  String substring(size_t from, size_t to = std::string::npos) const {
    return String(s_.substr(from, to));
  }
  int toInt() const {
    try {
      return std::stoi(s_);
    } catch (...) {
      return 0;
    }
  }
  float toFloat() const {
    try {
      return std::stof(s_);
    } catch (...) {
      return 0.0f;
    }
  }
  double toDouble() const {
    try {
      return std::stod(s_);
    } catch (...) {
      return 0.0;
    }
  }

  void replace(const String &from, const String &to) {
    size_t pos = 0;
    while ((pos = s_.find(from.s_, pos)) != std::string::npos) {
      s_.replace(pos, from.s_.length(), to.s_);
      pos += to.s_.length();
    }
  }

  void trim() {
    auto notspace = [](char c) { return !isspace(c); };
    auto front = std::find_if(s_.begin(), s_.end(), notspace);
    auto back = std::find_if(s_.rbegin(), s_.rend(), notspace);
    s_ = (front < back.base())
             ? std::string(front, back.base())
             : "";
  }

  int indexOf(const String &sub) const {
    auto pos = s_.find(sub.s_);
    return pos == std::string::npos ? -1 : static_cast<int>(pos);
  }
  int lastIndexOf(const String &sub) const {
    auto pos = s_.rfind(sub.s_);
    return pos == std::string::npos ? -1 : static_cast<int>(pos);
  }

  void clear() { s_.clear(); }
  bool isEmpty() const { return s_.empty(); }

  operator std::string() const { return s_; }

 private:
  std::string s_;
};

#define LOW 0
#define HIGH 1
#define INPUT 0x01
#define OUTPUT 0x03
#define INPUT_PULLUP 0x05
#define INPUT_PULLDOWN 0x08
#define CHANGE 2
#define FALLING 3
#define RISING 4

uint32_t millis();
uint32_t micros();
void delay(uint32_t ms);
void delayMicroseconds(uint32_t us);
void yield();

void pinMode(uint8_t pin, uint8_t mode);
void digitalWrite(uint8_t pin, uint8_t val);
int digitalRead(uint8_t pin);
uint16_t analogRead(uint8_t pin);
void analogWrite(uint8_t pin, uint16_t val);
void analogReference(uint8_t mode);

long random(long max);
long random(long min, long max);
void randomSeed(uint32_t seed);

long map(long x, long in_min, long in_max, long out_min, long out_max);

void interrupts();
void noInterrupts();
void attachInterrupt(uint8_t pin, void (*)(void), int mode);
void detachInterrupt(uint8_t pin);

class __FlashStringHelper {
 public:
  __FlashStringHelper(const char *s) : str_(s) {}
  operator const char *() const { return str_; }
  const char *c_str() const { return str_; }
  size_t length() const { return strlen(str_); }

 private:
  const char *str_;
};
#define F(str) __FlashStringHelper(str)

class SerialClass {
 public:
  void begin(uint32_t baud) {}
  void end() {}
  int available() { return 0; }
  int peek() { return -1; }
  int read() { return -1; }
  size_t write(uint8_t c) { return 1; }
  size_t write(const uint8_t *buf, size_t len) { return len; }
  void flush() {}
  operator bool() { return false; }
  void print(const char *s) {}
  void println() {}
  void println(const char *s) {}
  void println(const String &s) {}
  template <typename T>
  void print(T v) {}
  template <typename T>
  void println(T v) {}
  size_t printf(const char *fmt, ...) { return 0; }
  int availableForWrite() { return 256; }
};
extern SerialClass Serial;

class IPAddress {
 public:
  IPAddress() : addr_{0, 0, 0, 0} {}
  IPAddress(uint8_t o1, uint8_t o2, uint8_t o3, uint8_t o4)
      : addr_{o1, o2, o3, o4} {}
  IPAddress(uint32_t raw) {
    addr_[0] = (raw >> 0) & 0xFF;
    addr_[1] = (raw >> 8) & 0xFF;
    addr_[2] = (raw >> 16) & 0xFF;
    addr_[3] = (raw >> 24) & 0xFF;
  }
  uint8_t operator[](int i) const { return addr_[i]; }
  uint8_t &operator[](int i) { return addr_[i]; }
  operator uint32_t() const {
    return addr_[0] | (addr_[1] << 8) | (addr_[2] << 16) | (addr_[3] << 24);
  }
  operator bool() const {
    return addr_[0] != 0 || addr_[1] != 0 || addr_[2] != 0 || addr_[3] != 0;
  }
  String toString() const {
    char buf[16];
    snprintf(buf, sizeof(buf), "%d.%d.%d.%d", addr_[0], addr_[1], addr_[2],
             addr_[3]);
    return String(buf);
  }
  bool operator==(const IPAddress &other) const {
    return addr_[0] == other.addr_[0] && addr_[1] == other.addr_[1] &&
           addr_[2] == other.addr_[2] && addr_[3] == other.addr_[3];
  }

 private:
  uint8_t addr_[4];
};

typedef void *SemaphoreHandle_t;
#define pdTRUE 1
#define pdFALSE 0
typedef uint32_t TickType_t;

inline SemaphoreHandle_t xSemaphoreCreateMutex() { return new int(1); }
inline bool xSemaphoreTake(SemaphoreHandle_t m, TickType_t t) { return true; }
inline bool xSemaphoreGive(SemaphoreHandle_t m) { return true; }

#endif
