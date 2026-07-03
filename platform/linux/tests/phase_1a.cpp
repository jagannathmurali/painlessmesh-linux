#include "catch2/catch.hpp"

#include "WiFi.h"
#include "wifi_test.h"

#include <cstring>

static int16_t pollUntilComplete() {
  auto count = WiFi.scanComplete();
  while (count == WIFI_SCAN_RUNNING) {
    delay(10);
    count = WiFi.scanComplete();
  }
  return count;
}

TEST_CASE("Async scan lifecycle returns expected AP count", "[wifi][scan]") {
  pm_linux::test::setScanFixture(pm_linux::test::ScanFixture::Success);

  auto result = WiFi.scanNetworks(true, false);
  REQUIRE(result == WIFI_SCAN_RUNNING);

  auto count = pollUntilComplete();
  REQUIRE(count == 3);
}

TEST_CASE("Data accessors return correct values per AP", "[wifi][scan]") {
  pm_linux::test::setScanFixture(pm_linux::test::ScanFixture::Success);

  WiFi.scanNetworks(true, false);
  auto count = pollUntilComplete();
  REQUIRE(count == 3);

  SECTION("SSID") {
    REQUIRE(WiFi.SSID(0) == "mesh-1234");
    REQUIRE(WiFi.SSID(1) == "mesh-5678");
    REQUIRE(WiFi.SSID(2) == "office-wifi");
  }

  SECTION("RSSI") {
    REQUIRE(WiFi.RSSI(0) == -45);
    REQUIRE(WiFi.RSSI(1) == -67);
    REQUIRE(WiFi.RSSI(2) == -80);
  }

  SECTION("BSSID") {
    const uint8_t expected[][6] = {
        {0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0x01},
        {0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0x02},
        {0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0x03}};
    for (int i = 0; i < 3; ++i) {
      auto* bssid = WiFi.BSSID(i);
      REQUIRE(std::memcmp(bssid, expected[i], 6) == 0);
    }
  }

  SECTION("BSSID with output buffer") {
    uint8_t buf[6];
    const uint8_t expected[] = {0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0x01};
    WiFi.BSSID(buf, 0);
    REQUIRE(std::memcmp(buf, expected, 6) == 0);
  }

  SECTION("Channel") {
    REQUIRE(WiFi.channel(0) == 6);
    REQUIRE(WiFi.channel(1) == 1);
    REQUIRE(WiFi.channel(2) == 11);
  }

  SECTION("Encryption type") {
    REQUIRE(WiFi.encryptionType(0) == WIFI_AUTH_WPA2_PSK);
    REQUIRE(WiFi.encryptionType(1) == WIFI_AUTH_WPA2_PSK);
    REQUIRE(WiFi.encryptionType(2) == WIFI_AUTH_WPA_PSK);
  }
}

TEST_CASE("scanDelete clears results and resets scanComplete", "[wifi][scan]") {
  pm_linux::test::setScanFixture(pm_linux::test::ScanFixture::Success);

  WiFi.scanNetworks(true, false);
  pollUntilComplete();
  REQUIRE(WiFi.scanComplete() == 3);

  WiFi.scanDelete();
  REQUIRE(WiFi.scanComplete() == 0);
}

TEST_CASE("Repeated scan replaces previous results", "[wifi][scan]") {
  pm_linux::test::setScanFixture(pm_linux::test::ScanFixture::Success);

  WiFi.scanNetworks(true, false);
  pollUntilComplete();
  REQUIRE(WiFi.scanComplete() == 3);

  pm_linux::test::setScanFixture(pm_linux::test::ScanFixture::Empty);
  WiFi.scanNetworks(true, false);
  auto count = pollUntilComplete();
  REQUIRE(count == 0);
}

TEST_CASE("Empty scan fixture returns zero APs", "[wifi][scan]") {
  pm_linux::test::setScanFixture(pm_linux::test::ScanFixture::Empty);

  WiFi.scanNetworks(true, false);
  auto count = pollUntilComplete();
  REQUIRE(count == 0);
}

TEST_CASE("Scan failure returns WIFI_SCAN_FAILED", "[wifi][scan]") {
  pm_linux::test::setScanFixture(pm_linux::test::ScanFixture::Failure);

  auto result = WiFi.scanNetworks(true, false);
  REQUIRE(result == WIFI_SCAN_FAILED);

  auto count = WiFi.scanComplete();
  REQUIRE(count == WIFI_SCAN_FAILED);
}

TEST_CASE("Scan while already running returns WIFI_SCAN_FAILED", "[wifi][scan]") {
  pm_linux::test::setScanFixture(pm_linux::test::ScanFixture::Success);

  auto first = WiFi.scanNetworks(true, false);
  REQUIRE(first == WIFI_SCAN_RUNNING);

  auto second = WiFi.scanNetworks(true, false);
  REQUIRE(second == WIFI_SCAN_FAILED);

  pollUntilComplete();
}

TEST_CASE("Out-of-bounds index returns empty or zero", "[wifi][scan]") {
  pm_linux::test::setScanFixture(pm_linux::test::ScanFixture::Success);

  WiFi.scanNetworks(true, false);
  pollUntilComplete();

  REQUIRE(WiFi.SSID(999) == String());
  REQUIRE(WiFi.RSSI(999) == 0);

  const uint8_t* bssid = WiFi.BSSID(999);
  uint8_t zero[6] = {};
  REQUIRE(std::memcmp(bssid, zero, 6) == 0);

  REQUIRE(WiFi.channel(999) == 0);
  REQUIRE(WiFi.encryptionType(999) == AUTH_MODE_INVALID);

  uint8_t buf[6] = {1, 2, 3, 4, 5, 6};
  WiFi.BSSID(buf, 999);
  REQUIRE(std::memcmp(buf, zero, 6) == 0);
}

TEST_CASE("Sync scanNetworks returns count immediately", "[wifi][scan]") {
  pm_linux::test::setScanFixture(pm_linux::test::ScanFixture::Success);

  auto count = WiFi.scanNetworks();
  REQUIRE(count == 3);

  REQUIRE(WiFi.SSID(0) == "mesh-1234");
}

TEST_CASE("scanDelete called twice is safe", "[wifi][scan]") {
  pm_linux::test::setScanFixture(pm_linux::test::ScanFixture::Success);

  WiFi.scanNetworks(true, false);
  pollUntilComplete();

  WiFi.scanDelete();
  WiFi.scanDelete();
  REQUIRE(WiFi.scanComplete() == 0);
}
