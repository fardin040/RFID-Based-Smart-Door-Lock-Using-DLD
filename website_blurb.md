# RFID-Based Smart Door Lock (Digital Logic Design)

**Group 13 · ETE Department · DLD Course Project**

A door-lock system where an RFID card grants access, but the microcontroller never makes the actual lock decision — every control function (unlocking, timed auto re-lock, status memory, alarms, and an entry counter) is built entirely from 7400-series TTL logic: flip-flops, logic gates, and a 555 timer.

**Highlights**
- Arduino restricted to a single sensing role — reads the RFID UID and outputs one HIGH/LOW signal
- 74LS74 D flip-flop latches an access-granted status, independent of a 555-timed 5-second auto re-lock
- Logic-gate network (AND/OR/NOT) drives a confirmation beep, a manual exit button, and a distinct wrong-card alarm
- 74LS90 counter + 7-segment display tracks total successful entries
- Fully built and debugged on a real breadboard — relay switching, timing, and noise/stability issues solved through hands-on iteration, not simulation

**Stack:** Arduino Uno, MFRC522 RFID, 74LS04/08/32/74/90, 74LS47/74HC47, NE555, relay module

[View full write-up and code on GitHub →](#)

---
*Swap the "#" above with your actual GitHub repo URL once it's created.*
