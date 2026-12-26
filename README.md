# SPEED-LOCK RURAL

Solar, camera-free speed warning and crossing-exposure node for rural highways.

CoERS IIT Madras Road Safety Hackathon 2027 | Safer Speeds on Rural Roads and Highways
Team: Judson Paul P, Santhosh B, Abinaya G, Shenbagavalli | Department of EEE, KIT Coimbatore

## States

| Speed | Crossing | State | Output | Event |
|---|---|---|---|---|
| Normal | Clear | IDLE | Off | - |
| Over | Clear | SPEED_ALERT | Sequential amber | overspeed_event |
| Normal | Occupied | PRESENCE_CUE | Steady low amber | crossing_occupancy |
| Over | Occupied | CONFLICT_ALERT | Flashing amber and beacon | coincident_presence_event |

The demo speed limit is 60 km/h (`LIMIT_KMH`).

## Repository

    firmware/    ESP32 sketch
    simulation/  Wokwi circuit and library list
    hardware/    Wiring and bill of materials
    tests/       Logic test that runs on a PC
    docs/        Idea description (PDF)

## Run the simulation
1. Create an ESP32 project at https://wokwi.com.
2. Paste `firmware/speed_lock_rural/speed_lock_rural.ino` into `sketch.ino`.
3. Use `simulation/diagram.json`, and add the Adafruit NeoPixel library.
4. In the Serial Monitor, send `S:40`, `S:76`, `S:58`, `S:0`, then `C:1` and `S:76`.

## Run the logic test

    g++ -std=c++17 -Itests tests/test_logic.cpp -o test_logic && ./test_logic

It checks the four states, the second crossing input, radar frame parsing and the radar timeout,
using stand-ins for the hardware. It does not test real sensors.

## Status
- Done: state logic, serial test commands, event and speed-response output, LD2415H frame parser.
- Not yet done: LD2451 parser, clock and SD logging, high-intensity LED drivers, solar power
  hardware, field testing.

## Limits
- Crossing overlap is exposure, not a confirmed near-miss.
- The effect of the warning on driver speed is unproven.
- Advisory only: no cameras, personal data or automated fines.
