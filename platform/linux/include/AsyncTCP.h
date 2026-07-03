#ifndef _PAINLESSMESH_LINUX_ASYNCTCP_H_
#define _PAINLESSMESH_LINUX_ASYNCTCP_H_

#include <cstdint>
#include <cstddef>
#include <functional>
#include <memory>

#include "Arduino.h"

class AsyncClient;

using AConnectHandler = std::function<void(void *, AsyncClient *)>;
using ADisconnectHandler = std::function<void(void *, AsyncClient *)>;
using ADataHandler = std::function<void(void *, AsyncClient *, void *, size_t)>;
using AAckHandler = std::function<void(void *, AsyncClient *, size_t, uint32_t)>;
using AErrorHandler = std::function<void(void *, AsyncClient *, int8_t)>;
using ATimeoutHandler = std::function<void(void *, AsyncClient *, uint32_t)>;

class AsyncClient {
 public:
  AsyncClient() {}
  ~AsyncClient() {}

  bool connect(IPAddress ip, uint16_t port) { return false; }
  bool connect(const char *host, uint16_t port) { return false; }

  size_t write(const char *data, size_t len) { return len; }
  size_t write(const char *data, size_t len, uint8_t apiflags) { return len; }
  size_t write(String data) { return data.length(); }

  void send() {}
  void ack(size_t len) {}

  bool freeable() { return true; }
  void abort() {}

  void close(bool now = true) {}
  bool connected() { return false; }

  void onConnect(AConnectHandler cb, void *arg = nullptr) { (void)arg; }
  void onDisconnect(ADisconnectHandler cb, void *arg = nullptr) { (void)arg; }
  void onData(ADataHandler cb, void *arg = nullptr) { (void)arg; }
  void onAck(AAckHandler cb, void *arg = nullptr) { (void)arg; }
  void onError(AErrorHandler cb, void *arg = nullptr) { (void)arg; }
  void onTimeout(ATimeoutHandler cb, void *arg = nullptr) { (void)arg; }
  void onPoll(std::function<void(void *)> cb, void *arg = nullptr) {
    (void)arg;
  }

  void onConnect(std::nullptr_t, std::nullptr_t) {}
  void onDisconnect(std::nullptr_t, std::nullptr_t) {}
  void onData(std::nullptr_t, std::nullptr_t) {}
  void onAck(std::nullptr_t, std::nullptr_t) {}
  void onError(std::nullptr_t, std::nullptr_t) {}

  bool closed() { return true; }
  void stop() {}
  size_t space() { return 4096; }
  bool canSend() { return true; }

  IPAddress remoteIP() { return IPAddress(0, 0, 0, 0); }
  uint16_t remotePort() { return 0; }
  IPAddress localIP() { return IPAddress(0, 0, 0, 0); }
  uint16_t localPort() { return 0; }

  void setNoDelay(bool nodelay) {}
  void setAckTimeout(uint32_t timeout) {}

  bool free() { return true; }
};

using AClientConnectHandler = std::function<void(void *, AsyncClient *)>;

class AsyncServer {
 public:
  AsyncServer(uint16_t port) : _port(port) {}
  ~AsyncServer() {}

  void onClient(AClientConnectHandler cb, void *arg = nullptr) { (void)arg; }
  void onClient(std::nullptr_t, std::nullptr_t) {}
  void begin() {}
  void end() {}
  void setNoDelay(bool nodelay) {}

 private:
  uint16_t _port;
};

#endif
