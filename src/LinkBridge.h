#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <functional>

class LinkBridge {
 public:
  using Action = std::function<void()>;
  LinkBridge() = default;
  LinkBridge(const LinkBridge&) = delete;
  LinkBridge& operator=(const LinkBridge&) = delete;
  bool on(String command, Action action);
  bool digitalOutput(String label, uint8_t pin);
  bool begin(String name);
  void update();
  void setState(bool value);
  void onDisconnect(Action handler);
  bool connected() const;
  String getIP() const;
 private:
  struct Entry { String name; Action run; };
  Entry actions[16];
  int count=0, output=-1;
  int find(const String& command) const;
  String name, label, nonce, previous, line;
  enum Stage { Idle, SSID, Password, Waiting, Serving } stage=Idle;
  String ssid;
  WebServer server{80};
  Action lost;
  uint8_t keyBytes[16]{};
  uint32_t issued=0, lastSeen=0;
  bool live=false, lit=false;
  String mac(const String& message);
  bool allowed();
  void challenge();
  void control();
  void disconnect();
};

