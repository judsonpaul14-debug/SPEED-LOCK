#include <Adafruit_NeoPixel.h>

const int STRIP_PIN = 13, BEACON_PIN = 26, CROSS_PIN = 27;
const int CROSS2_PIN = 32;               // second roadside sensor
const int RADAR_RX = 16, RADAR_TX = 17;  // UART2, HLK-LD2415H, 9600 baud
const unsigned long RADAR_TIMEOUT_MS = 2000;
const int NUM_LEDS = 8;
const int LIMIT_KMH = 60;          // site speed limit

Adafruit_NeoPixel strip(NUM_LEDS, STRIP_PIN, NEO_GRB + NEO_KHZ800);

enum State { IDLE, SPEED_ALERT, PRESENCE_CUE, CONFLICT_ALERT };
const char* NAMES[] = {"IDLE", "SPEED_ALERT", "PRESENCE_CUE", "CONFLICT_ALERT"};
const char* EVENTS[] = {"-", "overspeed_event", "crossing_occupancy", "coincident_presence_event"};

State state = IDLE;
int speedKmh = 0, speedIn = 0, speedOut = 0;
bool serialCross = false;
bool radarActive = false;
unsigned long lastRadarMs = 0;

void setSpeed(int kmh) {
  speedKmh = kmh;
  if (speedKmh > 0) {
    if (speedIn == 0 && speedKmh > LIMIT_KMH) speedIn = speedKmh;
    if (speedIn > 0) speedOut = speedKmh;
  } else if (speedIn > 0) {          // vehicle has left the beam
    Serial.printf("RESPONSE,speed_in=%d,speed_out=%d,drop=%d\n",
                  speedIn, speedOut, speedIn - speedOut);
    speedIn = speedOut = 0;
  }
}

// LD2415H frame: V+076.3  ('+' approaching, '-' receding)
void handleRadarFrame(String frame) {
  frame.trim();
  if (!frame.startsWith("V+")) return;
  int kmh = frame.substring(2).toInt();
  if (kmh <= 0) return;
  radarActive = true;
  lastRadarMs = millis();
  setSpeed(kmh);
}

void handleCommand(String cmd) {
  cmd.trim();
  cmd.toUpperCase();
  if (cmd.startsWith("S:")) {
    radarActive = false;
    setSpeed(cmd.substring(2).toInt());
  } else if (cmd.startsWith("C:")) {
    serialCross = cmd.substring(2).toInt() == 1;
  }
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RADAR_RX, RADAR_TX);
  pinMode(BEACON_PIN, OUTPUT);
  pinMode(CROSS_PIN, INPUT_PULLDOWN);
  pinMode(CROSS2_PIN, INPUT_PULLDOWN);
  strip.begin();
  strip.setBrightness(150);
  strip.show();
  Serial.println("SPEED-LOCK RURAL ready. Send S:<kmh> or C:<0|1>");
  Serial.println("timestamp_ms,speed_kmh,crossing,state,event_type");
}

void loop() {
  if (Serial.available()) handleCommand(Serial.readStringUntil('\n'));

  if (Serial2.available()) handleRadarFrame(Serial2.readStringUntil('\n'));
  if (radarActive && millis() - lastRadarMs > RADAR_TIMEOUT_MS) {
    radarActive = false;
    setSpeed(0);
  }

  bool crossing = serialCross || digitalRead(CROSS_PIN) == HIGH
                  || digitalRead(CROSS2_PIN) == HIGH;
  bool over = speedKmh > LIMIT_KMH;
  State next = over ? (crossing ? CONFLICT_ALERT : SPEED_ALERT)
                    : (crossing ? PRESENCE_CUE : IDLE);

  if (next != state) {
    state = next;
    Serial.printf("%lu,%d,%d,%s,%s\n", millis(), speedKmh, crossing,
                  NAMES[state], EVENTS[state]);
  }

  unsigned long t = millis();
  strip.clear();
  bool beacon = false;
  if (state == SPEED_ALERT) {
    int head = (t / 100) % NUM_LEDS;
    for (int i = 0; i <= head; i++) strip.setPixelColor(i, strip.Color(255, 140, 0));
  } else if (state == PRESENCE_CUE) {
    strip.setPixelColor(0, strip.Color(60, 33, 0));
    strip.setPixelColor(NUM_LEDS - 1, strip.Color(60, 33, 0));
  } else if (state == CONFLICT_ALERT) {
    beacon = (t / 150) % 2;
    if (beacon) strip.fill(strip.Color(255, 140, 0));
  }
  digitalWrite(BEACON_PIN, beacon);
  strip.show();
  delay(10);
}
