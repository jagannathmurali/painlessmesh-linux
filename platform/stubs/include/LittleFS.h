#ifndef _PAINLESSMESH_STUB_LITTLEFS_H_
#define _PAINLESSMESH_STUB_LITTLEFS_H_

#include <cstddef>

class LittleFSFS {
 public:
  bool begin(bool formatOnFail = false, const char *basePath = "/littlefs",
             size_t maxOpenFiles = 10, const char *partitionLabel = NULL) {
    return false;
  }
  bool end() { return true; }
  bool format() { return true; }
  bool exists(const char *path) { return false; }
  bool remove(const char *path) { return true; }
  bool rename(const char *from, const char *to) { return true; }
  size_t totalBytes() { return 0; }
  size_t usedBytes() { return 0; }
};

extern LittleFSFS LittleFS;

#endif
