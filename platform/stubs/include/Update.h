#ifndef _PAINLESSMESH_STUB_UPDATE_H_
#define _PAINLESSMESH_STUB_UPDATE_H_

#include <cstdint>
#include <cstddef>

#define UPDATE_SIZE_UNKNOWN 0xFFFFFFFF

class UpdateClass {
 public:
  bool begin(size_t size, int command = 0, int ledPin = -1, int ledOn = 0,
             uint8_t sign = 0) {
    return false;
  }
  size_t write(const uint8_t *data, size_t len) { return 0; }
  bool end() { return false; }
  bool end(bool evenIfRemaining) { return false; }
  bool abort() { return true; }
  void printError() {}
  template <typename T>
  void printError(T &) {}
  bool hasError() { return true; }
  int getError() { return 0; }
  void clearError() {}
  bool isRunning() { return false; }
  size_t size() { return 0; }
  void setMD5(const char *md5) {}
  const char *md5String() { return ""; }
};

extern UpdateClass Update;

#define UPDATE_ERROR_OK 0
#define UPDATE_ERROR_WRITE 1
#define UPDATE_ERROR_ERASE 2
#define UPDATE_ERROR_READ 3
#define UPDATE_ERROR_SPACE 4
#define UPDATE_ERROR_SIZE 5
#define UPDATE_ERROR_STREAM 6
#define UPDATE_ERROR_MD5 7
#define UPDATE_ERROR_MAGIC_BYTE 8
#define UPDATE_ERROR_ACTIVATE 9
#define UPDATE_ERROR_NO_PARTITION 10
#define UPDATE_ERROR_BAD_ARGUMENT 11
#define UPDATE_ERROR_ABORT 12

#endif
