#include "WiFi.h"
#include <ArduinoJson.h>
#include <fstream>
#include <sstream>
#include <cstdio>
#include <string>

namespace {
int g_fixtureIndex = 0;
}

namespace pm_linux::detail {

void mockSetScanFixture(int index) {
  g_fixtureIndex = index;
}

bool mockLoadScanResults(std::vector<WiFiClass::ScanRecord>& results) {
  static const char* fixtureFiles[] = {
      "scan_success.json",
      "scan_empty.json",
      "scan_failure.json"
  };

  if (g_fixtureIndex < 0 || g_fixtureIndex >= 3) {
    return false;
  }

  std::string path = FIXTURE_DIR;
  path += "/";
  path += fixtureFiles[g_fixtureIndex];

  std::ifstream file(path.c_str());
  if (!file.is_open()) {
    return false;
  }

  std::stringstream buffer;
  buffer << file.rdbuf();
  std::string contents = buffer.str();

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, contents.c_str());
  if (err) {
    return false;
  }

  JsonArray arr = doc["ap"].as<JsonArray>();
  if (arr.isNull()) {
    return false;
  }

  results.reserve(arr.size());

  for (JsonVariant ap : arr) {
    WiFiClass::ScanRecord record;

    const char* ssid = ap["ssid"];
    record.ssid = ssid ? String(ssid) : String();

    const char* bssidStr = ap["bssid"];
    if (bssidStr) {
      unsigned int b[6];
      if (std::sscanf(bssidStr, "%02x:%02x:%02x:%02x:%02x:%02x",
                      &b[0], &b[1], &b[2], &b[3], &b[4], &b[5]) == 6) {
        for (int i = 0; i < 6; ++i) {
          record.bssid[i] = static_cast<uint8_t>(b[i]);
        }
      }
    }

    record.rssi = ap["rssi"] | 0;
    record.channel = ap["channel"] | 0;
    record.encryption = static_cast<wl_auth_mode_t>(ap["encryption"] | 0);

    results.push_back(record);
  }

  return true;
}

}  // namespace pm_linux::detail
