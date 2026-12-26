// Minimal host stubs so the firmware logic can run on a PC.
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <deque>
struct String {
  std::string s;
  String() {}
  String(const char* c) : s(c) {}
  void trim() { while (!s.empty() && isspace((unsigned char)s.back())) s.pop_back(); }
  void toUpperCase() { for (auto& c : s) c = toupper((unsigned char)c); }
  bool startsWith(const char* p) const { return s.rfind(p, 0) == 0; }
  String substring(int i) const { String r; r.s = s.substr(i); return r; }
  long toInt() const { return atol(s.c_str()); }
};
struct FakeSerial {
  std::deque<std::string> in;
  template <class... A> void begin(A...) {}
  void println(const char* t) { puts(t); }
  template <class... A> void printf(const char* f, A... a) { std::printf(f, a...); }
  int available() { return in.size(); }
  String readStringUntil(char) { String r; r.s = in.front(); in.pop_front(); return r; }
} Serial, Serial2;
#define SERIAL_8N1 0
#define OUTPUT 1
#define INPUT_PULLDOWN 2
#define HIGH 1
#define NEO_GRB 0
#define NEO_KHZ800 0
static unsigned long fakeMs = 0;
static int pins[40];
inline void pinMode(int, int) {}
inline int digitalRead(int p) { return pins[p]; }
inline void digitalWrite(int, int) {}
inline unsigned long millis() { return fakeMs; }
inline void delay(int d) { fakeMs += d; }
struct Adafruit_NeoPixel {
  Adafruit_NeoPixel(int, int, int) {}
  void begin() {} void show() {} void clear() {} void setBrightness(int) {}
  void setPixelColor(int, uint32_t) {} void fill(uint32_t) {}
  uint32_t Color(int, int, int) { return 0; }
};
