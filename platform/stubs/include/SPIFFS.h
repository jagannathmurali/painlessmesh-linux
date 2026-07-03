#ifndef _PAINLESSMESH_STUB_SPIFFS_H_
#define _PAINLESSMESH_STUB_SPIFFS_H_

#include <cstddef>
#include <string>

class File {
 public:
  bool seek(uint32_t pos) { return false; }
  size_t position() { return 0; }
  size_t size() { return 0; }
  int available() { return 0; }
  int read() { return -1; }
  size_t read(uint8_t *buf, size_t len) { return 0; }
  size_t write(uint8_t c) { return 1; }
  size_t write(const uint8_t *buf, size_t len) { return len; }
  void close() {}
  template <typename T>
  void print(T v) {}
  template <typename T>
  void println(T v) {}
  operator bool() { return false; }
  const char *name() { return ""; }
  bool isFile() { return true; }
  bool isDirectory() { return false; }
};

class SPIFFSFS {
 public:
  bool begin(bool formatOnFail = false, const char *basePath = "/spiffs",
             size_t maxOpenFiles = 10, const char *partitionLabel = NULL) {
    return false;
  }
  bool end() { return true; }
  bool format() { return true; }
  bool exists(const char *path) { return false; }
  bool exists(const std::string &path) { return false; }
  bool remove(const char *path) { return true; }
  bool rename(const char *from, const char *to) { return true; }
  File open(const char *path, const char *mode) { return File(); }
  File open(const std::string &path, const char *mode) { return File(); }
  size_t totalBytes() { return 0; }
  size_t usedBytes() { return 0; }
};

extern SPIFFSFS SPIFFS;

#endif
