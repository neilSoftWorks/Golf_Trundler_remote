# Golf Trundler Progress (Remote Side)

## 1. Hardware Status
- [x] **Display:** 1.8" TFT (ST7735) / 2.4" TFT (ILI9341).
- [x] **Controls:** 5-Button D-Pad configuration.
- [x] **Wireless:** ESP-NOW active.

## 2. Firmware Features
### A. Interface
- **Dashboard:** Shows Battery, Amps (L/R), RPM (L/R), and Odometer.
- **Mode Aware:**
    - Detects if Cart is in **Remote Mode** or **Manual Mode**.
    - If Manual: Displays "MANUAL LOCKED" and shows the **Knob Setting** (`SET: 150`).
    - If Remote: Displays "DRIVE" and shows **Stick Command** (`CMD: 200`).

### B. Control Logic
- **Architecture:** **Direct Wheel Control**. ESP32 now performs all mixing math to support 4-wheel tank drive dynamics.
- **Ramping:** Smooth acceleration/deceleration.
- **Soft Stop:** "Stop" button ramps speed to 0 before disengaging.
- **Coasting:** Toggleable coast mode.

## 3. Todo
- [ ] Enclosure design (Handheld).
- [ ] Battery integration (LiPo + Charging).
- [ ] Sleep mode implementation (Deep Sleep after 5min idle).
