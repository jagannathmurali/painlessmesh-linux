#ifndef _PAINLESSMESH_LINUX_WIFI_H_
#define _PAINLESSMESH_LINUX_WIFI_H_

#include <cstdint>
#include <cstddef>
#include <cstring>
#include <functional>
#include <string>
#include <vector>
#include "Arduino.h"
#include <ESP.h>

#define WIFI_SCAN_RUNNING  -1
#define WIFI_SCAN_FAILED   -2

enum wl_status_t {
  WL_NO_SHIELD = 255,
  WL_IDLE_STATUS = 0,
  WL_NO_SSID_AVAIL = 1,
  WL_SCAN_COMPLETED = 2,
  WL_CONNECTED = 3,
  WL_CONNECT_FAILED = 4,
  WL_CONNECTION_LOST = 5,
  WL_DISCONNECTED = 6
};

enum wl_auth_mode_t {
  AUTH_MODE_INVALID = 0,
  WIFI_AUTH_OPEN = 1,
  WIFI_AUTH_WEP = 2,
  WIFI_AUTH_WPA_PSK = 3,
  WIFI_AUTH_WPA2_PSK = 4,
  WIFI_AUTH_WPA_WPA2_PSK = 5,
  WIFI_AUTH_WPA2_ENTERPRISE = 6
};

enum WiFiMode_t {
  WIFI_MODE_NULL = 0,
  WIFI_MODE_STA = 1,
  WIFI_MODE_AP = 2,
  WIFI_MODE_APSTA = 3,
  WIFI_MODE_MAX
};

#define WIFI_AP WiFiMode_t::WIFI_MODE_AP
#define WIFI_STA WiFiMode_t::WIFI_MODE_STA
#define WIFI_AP_STA WiFiMode_t::WIFI_MODE_APSTA

enum WiFiEvent_t {
  SYSTEM_EVENT_WIFI_READY = 0,
  SYSTEM_EVENT_SCAN_DONE = 1,
  SYSTEM_EVENT_STA_START = 2,
  SYSTEM_EVENT_STA_STOP = 3,
  SYSTEM_EVENT_STA_CONNECTED = 4,
  SYSTEM_EVENT_STA_DISCONNECTED = 5,
  SYSTEM_EVENT_STA_AUTHMODE_CHANGE = 6,
  SYSTEM_EVENT_STA_GOT_IP = 7,
  SYSTEM_EVENT_STA_LOST_IP = 8,
  SYSTEM_EVENT_AP_START = 9,
  SYSTEM_EVENT_AP_STOP = 10,
  SYSTEM_EVENT_AP_STACONNECTED = 11,
  SYSTEM_EVENT_AP_STADISCONNECTED = 12,
  SYSTEM_EVENT_AP_STAIPASSIGNED = 13,
  SYSTEM_EVENT_AP_PROBEREQRECVED = 14,
  SYSTEM_EVENT_GOT_IP6 = 15,
  SYSTEM_EVENT_ETH_START = 16,
  SYSTEM_EVENT_ETH_STOP = 17,
  SYSTEM_EVENT_ETH_CONNECTED = 18,
  SYSTEM_EVENT_ETH_DISCONNECTED = 19,
  SYSTEM_EVENT_ETH_GOT_IP = 20,
  SYSTEM_EVENT_MAX
};

struct WiFiEventInfo_t {};

typedef uint32_t WiFiEventId_t;

class WiFiClass {
 public:
  struct ScanRecord {
    String ssid;
    uint8_t bssid[6];
    int32_t rssi;
    int32_t channel;
    wl_auth_mode_t encryption;
  };

  wl_status_t begin(const char *ssid, const char *passphrase = NULL,
                    int32_t channel = 0, const uint8_t *bssid = NULL,
                    bool connect = true) {
    return WL_CONNECTED;
  }
  void disconnect(bool wifioff = false) {}
  wl_status_t status() { return WL_CONNECTED; }

  bool mode(WiFiMode_t m) { return true; }

  bool setAutoConnect(bool autoConnect) { return true; }
  bool setAutoReconnect(bool autoReconnect) { return true; }
  bool persistent(bool persistent) { return true; }

  int16_t scanNetworks();
  int16_t scanNetworks(bool async, bool show_hidden);
  int16_t scanNetworks(bool async, bool show_hidden, bool passive,
                       uint32_t max_ms_per_chan);
  int16_t scanNetworks(bool async, bool show_hidden, bool passive,
                       uint32_t max_ms_per_chan, uint8_t channel);
  int16_t scanComplete();
  void scanDelete();

  String SSID() { return String(); }
  String SSID(int networkItem);
  int32_t RSSI(int networkItem);
  const uint8_t *BSSID(int networkItem);
  uint8_t *BSSID(uint8_t *bssid, int networkItem = 0);
  int32_t channel(int networkItem = 0);
  wl_auth_mode_t encryptionType(int networkItem);

  IPAddress localIP() { return IPAddress(0, 0, 0, 0); }
  IPAddress subnetMask() { return IPAddress(255, 255, 255, 0); }
  IPAddress gatewayIP() { return IPAddress(0, 0, 0, 0); }
  IPAddress dnsIP() { return IPAddress(0, 0, 0, 0); }
  uint8_t *macAddress(uint8_t *mac) {
    mac[0] = 0; mac[1] = 0; mac[2] = 0;
    mac[3] = 0; mac[4] = 0; mac[5] = 0;
    return mac;
  }
  const char *getHostname() { return "painlessmesh-linux"; }
  bool setHostname(const char *hostname) { return true; }

  bool softAP(const char *ssid, const char *passphrase = NULL,
              int channel = 1, int ssid_hidden = 0, int max_connection = 4) {
    return true;
  }
  bool softAPConfig(IPAddress local_ip, IPAddress gateway,
                    IPAddress subnet) {
    return true;
  }
  uint8_t *softAPmacAddress(uint8_t *mac) { return macAddress(mac); }

  WiFiEventId_t onEvent(
      std::function<void(WiFiEvent_t, WiFiEventInfo_t)> cb,
      WiFiEvent_t event = SYSTEM_EVENT_MAX) {
    return 0;
  }
  bool removeEvent(WiFiEventId_t id) { return true; }

 private:
  std::vector<ScanRecord> scanResults_;
  int16_t scanStatus_ = 0;
  uint32_t scanStartMs_ = 0;
};

extern WiFiClass WiFi;

#endif
