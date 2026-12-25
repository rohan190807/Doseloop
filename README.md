# 💊 DoseLoop

**A smart medicine reminder box with an automatic lid, built on the Arduino UNO R4 Minima.**

DoseLoop reminds the user to take medicine at scheduled times using sound, light and motion. It tells the user which compartment to use, and it opens and closes the lid on its own.

---

## ✨ How It Works

1. **Scheduled alert:** At the set time, the buzzer beeps and the lid opens automatically. If the user does nothing, the buzzer keeps sounding for one minute.
2. **Compartment indicator:** The LED of the compartment that holds the dose lights up, so the user knows exactly which medicine to take.
3. **Acknowledgement:** After taking the medicine, the user presses the button for that compartment. The buzzer and LED stop immediately, and the lid closes smoothly after a short delay.
4. **Manual open button:** A separate button on the outside of the box lets the user open or close the lid whenever needed, for example to refill medicine.

---

## 🧰 Hardware Used

| Component                          | Purpose                           |
|------------------------------------|-----------------------------------|
| Arduino UNO R4 Minima              | Main controller with built-in RTC |
| TM1637 4-digit 7-segment display   | Shows the current time            |
| Active buzzer                      | Audible alarm                     |
| 3 × LEDs (with resistors)          | Compartment indicators            |
| 3 × push buttons                   | Acknowledge each dose             |
| 1 × push button                    | Manual lid open/close             |
| Servo motor                        | Opens and closes the lid          |
| Capacitor (470 µF or more)         | Smooths servo supply spikes       |
| Jumper wires, box, 5V power source | Assembly and power                |

---

## 🔌 Pin Connections

| Part | Arduino Pin |
|---|---|
| TM1637 CLK / DIO | D2 / D3 |
| Buzzer (+) | D8 |
| Servo signal | D13 |
| Dose buttons 1 / 2 / 3 | D9 / D10 / D11 |
| LEDs 1 / 2 / 3 | D5 / D6 / D7 |
| Manual lid button | D12 |

All buttons are wired between the pin and GND (internal pull-ups are used, so no external resistors are needed).

---

## 🧠 Software Highlights

- **Non-blocking code:** timing uses `millis()` instead of `delay()`, so the display, buttons, buzzer and servo all run together without freezing.
- **Edge detection and debouncing:** a button counts only once per press, and contact bounce is ignored.
- **Smooth lid motion:** the servo moves 1° every 20 ms toward a target angle instead of jumping.
- **Scalable alarms:** alarm times are stored in arrays, so adding a dose means adding one entry.
- **Single decision for the lid:** the lid opens if an alarm is ringing, the manual button is on, or the close delay is running. This keeps the different features from conflicting.

---

## ⚠️ Current Limitations

- The built-in RTC has no battery backup, so the time resets if power is lost.
- Alarm times are changed in code (no on-device setting yet).
- It reminds the user but does not check whether the medicine was actually taken.

## 🚀 Future Scope

- Backup battery on the VRTC pin so the clock survives power loss
- Buttons to set the time and alarms, saved in memory
- Repeating alert if a dose is missed
- Sensors to confirm medicine was taken
- Caregiver notification over WiFi (ESP32)

---

## ⚕️ Disclaimer

DoseLoop is a prototype built for a hackathon. It is a reminder aid and is not a certified medical device.

Built for **HackeZee, 2026**.
