#ifndef _PAINLESSMESH_STUB_ESP_H_
#define _PAINLESSMESH_STUB_ESP_H_

#include <cstdint>
#include <cstddef>
#include <string>

class ESPClass {
 public:
  uint32_t getFreeHeap() { return 1024 * 1024; }
  uint32_t getHeapSize() { return 1024 * 1024; }
  uint32_t getMinFreeHeap() { return 512 * 1024; }
  uint32_t getMaxAllocHeap() { return 256 * 1024; }
  void restart() {}
  uint32_t getChipId() { return 0; }
  const char *getSdkVersion() { return "linux-0.1.0"; }
  uint32_t getFreePsram() { return 0; }
  uint32_t getPsramSize() { return 0; }
  void reset() {}
  uint32_t getFreeSketchSpace() { return 0; }
  const char *getResetReason(uint32_t cpu_no = 0) { return "No info"; }
  uint32_t getCycleCount() { return 0; }
  void yield() {}
  void deepSleep(uint32_t time_us) {}
  void wdtFeed() {}
};

extern ESPClass ESP;

#endif
