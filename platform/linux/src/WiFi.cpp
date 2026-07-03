#include "WiFi.h"
#include <cstring>

#define SCAN_DELAY_MS 50

namespace pm_linux::detail {
bool mockLoadScanResults(std::vector<WiFiClass::ScanRecord>& results);
}

static int16_t performScan(std::vector<WiFiClass::ScanRecord>& results) {
  results.clear();
  if (!pm_linux::detail::mockLoadScanResults(results)) {
    return WIFI_SCAN_FAILED;
  }
  return static_cast<int16_t>(results.size());
}

int16_t WiFiClass::scanNetworks() {
  return scanNetworks(false, false, false, 0, 0);
}

int16_t WiFiClass::scanNetworks(bool async, bool show_hidden) {
  return scanNetworks(async, show_hidden, false, 0, 0);
}

int16_t WiFiClass::scanNetworks(bool async, bool show_hidden, bool passive,
                                uint32_t max_ms_per_chan) {
  return scanNetworks(async, show_hidden, passive, max_ms_per_chan, 0);
}

int16_t WiFiClass::scanNetworks(bool async, bool show_hidden, bool passive,
                                uint32_t max_ms_per_chan, uint8_t channel) {
  if (scanStatus_ == WIFI_SCAN_RUNNING) {
    return WIFI_SCAN_FAILED;
  }

  auto count = performScan(scanResults_);
  if (count == WIFI_SCAN_FAILED) {
    scanStatus_ = WIFI_SCAN_FAILED;
    return WIFI_SCAN_FAILED;
  }

  if (async) {
    scanStatus_ = WIFI_SCAN_RUNNING;
    scanStartMs_ = millis();
    return WIFI_SCAN_RUNNING;
  }

  scanStatus_ = count;
  return count;
}

int16_t WiFiClass::scanComplete() {
  if (scanStatus_ == WIFI_SCAN_RUNNING) {
    if (millis() - scanStartMs_ >= SCAN_DELAY_MS) {
      scanStatus_ = static_cast<int16_t>(scanResults_.size());
    }
  }
  return scanStatus_;
}

void WiFiClass::scanDelete() {
  scanResults_.clear();
  scanStatus_ = 0;
}

String WiFiClass::SSID(int networkItem) {
  if (networkItem < 0 || networkItem >= static_cast<int>(scanResults_.size())) {
    return String();
  }
  return scanResults_[networkItem].ssid;
}

int32_t WiFiClass::RSSI(int networkItem) {
  if (networkItem < 0 || networkItem >= static_cast<int>(scanResults_.size())) {
    return 0;
  }
  return scanResults_[networkItem].rssi;
}

const uint8_t* WiFiClass::BSSID(int networkItem) {
  if (networkItem < 0 || networkItem >= static_cast<int>(scanResults_.size())) {
    static uint8_t zero[6] = {};
    return zero;
  }
  return scanResults_[networkItem].bssid;
}

uint8_t* WiFiClass::BSSID(uint8_t* bssid, int networkItem) {
  if (networkItem < 0 || networkItem >= static_cast<int>(scanResults_.size())) {
    std::memset(bssid, 0, 6);
    return bssid;
  }
  std::memcpy(bssid, scanResults_[networkItem].bssid, 6);
  return bssid;
}

int32_t WiFiClass::channel(int networkItem) {
  if (networkItem < 0 || networkItem >= static_cast<int>(scanResults_.size())) {
    return 0;
  }
  return scanResults_[networkItem].channel;
}

wl_auth_mode_t WiFiClass::encryptionType(int networkItem) {
  if (networkItem < 0 || networkItem >= static_cast<int>(scanResults_.size())) {
    return AUTH_MODE_INVALID;
  }
  return scanResults_[networkItem].encryption;
}
