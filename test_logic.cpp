#include "Adafruit_NeoPixel.h"
#include "../firmware/speed_lock_rural/speed_lock_rural.ino"
#include <cassert>

static void send(const char* c) { Serial.in.push_back(c); loop(); }

int main() {
  setup();
  send("S:40"); assert(state == IDLE);
  send("S:76"); assert(state == SPEED_ALERT);
  send("S:58"); assert(state == IDLE);
  send("S:0");  assert(speedIn == 0);
  send("S:40"); send("C:1"); assert(state == PRESENCE_CUE);
  send("S:76"); assert(state == CONFLICT_ALERT);
  send("C:0");  send("S:0"); assert(state == IDLE);

  pins[32] = HIGH; loop(); assert(state == PRESENCE_CUE);
  pins[32] = 0;    loop(); assert(state == IDLE);

  Serial2.in.push_back("V+076.3\r"); loop(); assert(state == SPEED_ALERT);
  Serial2.in.push_back("V-090.0\r"); loop(); assert(speedKmh == 76);
  fakeMs += 2500; loop(); assert(state == IDLE && speedIn == 0);

  puts("ALL TESTS PASSED");
}
