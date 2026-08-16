<p align="center">
  <img src="images/banner.png" width="480" alt="RFID-Based Smart Door Lock banner">
</p>

<h1 align="center">RFID-Based Smart Door Lock — Digital Logic Design</h1>

<p align="center">
  <b>Group 13</b> · Department of Electronics and Telecommunication Engineering (ETE)<br>
  Submitted to <b>Dr. Nursadul Mamun</b>, Assistant Professor, ETE
</p>

<p align="center">
  <img alt="status" src="https://img.shields.io/badge/status-working-brightgreen">
  <img alt="platform" src="https://img.shields.io/badge/platform-Arduino%20Uno-blue">
  <img alt="logic" src="https://img.shields.io/badge/logic-7400--series%20TTL-orange">
</p>

---

## Overview

A smart door lock where an **RFID card grants access**, but the Arduino is deliberately kept out of the decision-making loop. Its only job is reading the card's UID over SPI and outputting a single HIGH/LOW signal. **Every control decision after that — unlocking, timed auto re-lock, status memory, alarms, and entry counting — is implemented entirely in 7400-series TTL logic**: flip-flops, logic gates, and a 555 timer, with zero software in the control path.

This project was built to demonstrate practical, breadboard-level combinational and sequential digital logic design, not just simulate it.

## How It Works

1. A card is scanned on the MFRC522 RFID reader.
2. The Arduino checks the UID and pulses **one GPIO pin** HIGH if authorized (nothing more — no relay control, no timing, no lock logic).
3. That pulse clocks a **74LS74 D flip-flop**, latching an "Access Granted" status (Green/Red LEDs).
4. The same pulse, after inversion (**74LS04**), triggers a **555 timer** wired as a monostable — it unlocks the relay for a fixed ~5 seconds and then **auto re-locks itself**, entirely in hardware.
5. A **74LS32 OR gate** merges the automatic unlock with a manual "exit" pushbutton, so someone can leave without a card.
6. A **74LS08 AND gate** produces a short confirmation beep exactly when a valid scan triggers unlock.
7. A second Arduino signal drives a **wrong-card alarm** (distinct LED + longer buzzer tone) on unauthorized scans, merged into the buzzer path through a spare OR gate.
8. A **74LS90 decade counter + BCD-to-7-segment decoder** displays the running count of successful entries.
9. An **edge-detector extension** (reusing the flip-flop's second half) automatically clears the status LEDs the instant the door re-locks — no button press needed.

## Demo

<p align="center">
  <img src="images/demo_full_build.jpg" width="480" alt="Full breadboard build — 7-segment counter and status LEDs lit">
  <br><em>Full build: RFID logic, relay, and 74LS90/74LS47 entry counter (showing "0")</em>
</p>

<p align="center">
  <img src="images/demo_counter_leds.jpg" width="480" alt="Close-up of the 7-segment counter incrementing with status LEDs lit">
  <br><em>Counter incrementing after a valid scan, with green status LED lit</em>
</p>

## Hardware Used

| Category | Parts |
|---|---|
| Sensing | Arduino Uno, MFRC522 RFID Reader + cards |
| Combinational logic | 74LS04 (Hex Inverter), 74LS08 (Quad AND), 74LS32 (Quad OR) |
| Sequential logic | 74LS74 (Dual D Flip-Flop), 74LS90 (Decade Counter) |
| Timing | NE555 Timer (monostable, ~5s auto re-lock) |
| Display | 74LS47/74HC47 BCD-to-7-segment decoder + common-anode display |
| Actuation | 1-channel 5V relay module (onboard driver + flyback diode) |
| Drivers | 2N3904 NPN transistor (buzzer stage) |
| Indicators | Green/Red status LEDs, alarm LED, active buzzer |

Full bill of materials, exact pin-to-pin wiring for every IC, Boolean expressions, truth tables, timing diagrams, and the complete debugging/troubleshooting log are in [`docs/Project_Report.docx`](docs/) and [`docs/Project_Summary.pdf`](docs/).

## Firmware

The complete Arduino sketch is in [`arduino/rfid_smart_lock/rfid_smart_lock.ino`](arduino/rfid_smart_lock/rfid_smart_lock.ino). It only reads the RFID UID and drives two digital outputs — no lock/timing logic lives in software.

```cpp
#define OUT_PIN   7   // signal A -> valid-card pulse (74LS04 + 74LS74 CLK)
#define ALARM_PIN 6   // signal B -> wrong-card alarm pulse
```

## Key Design Decisions

- **Why a flip-flop *and* a 555 timer?** They're deliberately independent: the 555 provides a purely time-based unlock window with no memory, while the 74LS74 provides persistent status memory that outlives the timer — a genuine demonstration of sequential logic, not just timing.
- **Why is signal B (alarm) a documented exception to "one signal only"?** The base spec called for a single Arduino output; the wrong-card alarm extension deliberately adds a second, clearly separated signal so failed scans get distinct feedback — documented rather than hidden.
- **Relay polarity, decoupling capacitors, and ground routing** turned out to matter a lot at this circuit's scale (7+ ICs). See the troubleshooting log in the full report for real issues hit and fixed during the build (a swapped 555 pin 5/8, a level-vs-edge bug on the auto-clear extension, and noise coupling between adjacent Arduino signal pins).

## Repository Structure

```
├── README.md
├── arduino/
│   └── rfid_smart_lock/
│       └── rfid_smart_lock.ino
├── docs/
│   ├── Project_Report.docx      # full report: wiring, truth tables, viva Q&A, troubleshooting
│   └── Project_Summary.pdf      # one-page overview
└── images/
    ├── banner.png
    ├── demo_full_build.jpg
    ├── demo_counter_leds.jpg
    └── relay_module.jpg
```

## Future Improvements

- Multi-card whitelist stored in EEPROM
- Keypad-based PIN backup, OR'd into the existing relay-drive logic
- SD-card event logging (kept separate from the real-time lock decision)
- Opto-isolation between the logic board and the relay/lock supply

## License

This project is shared for educational purposes as part of a university Digital Logic Design course.
