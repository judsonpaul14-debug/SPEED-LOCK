# Wiring

| ESP32 pin | Connects to | Note |
|---|---|---|
| GPIO 16 (RX2) | Radar TX | 3.3 V UART |
| GPIO 17 (TX2) | Radar RX | |
| GPIO 27 | Presence sensor 1 OUT (or button) | Active HIGH |
| GPIO 32 | Presence sensor 2 OUT | Active HIGH |
| GPIO 13 | WS2812B data through 330 ohm | Bench only |
| GPIO 26 | Beacon (MOSFET gate for high-current LEDs) | |
| GND | All modules | Common ground |

The firmware parses HLK-LD2415H frames (9600 baud). The HLK-LD2451 (115200 baud) uses a
different protocol and its parser is not written yet. Check datasheets before powering modules.
