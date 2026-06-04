# Golf Trundler Progress (Remote Side)

## 1. Hardware Status
- [x] **MCU:** Migrated to ESP32-C3 SuperMini (16-pin).
- [x] **Controls:** 5-Button D-Pad configuration.
- [x] **Power:** TP4056 LiPo Charging + 100k/100k Resistor Divider for Battery Monitoring.
- [x] **Wireless:** ESP-NOW paired with Cart Controller.

## 2. Firmware Features
### A. Control Logic
- **Architecture:** Remote acts as a "dumb" input provider. All mixing, ramping, and cruise control math is handled securely on the Cart's ESP32.
- **Button Mapping:** FWD/REV increment/decrement discrete speed levels (-10 to 20). LEFT/RIGHT apply steering bias. STOP toggles active drive state.
- **Reverse Support:** Remote is fully authorized to command reverse speeds (-1 to -10), overriding local cart restrictions.
- **Safe Stop:** Pressing STOP while in reverse acts as an emergency reset (forces speed to 0). Pressing STOP while moving forward preserves the speed level for seamless resuming.

### B. Telemetry
- **Battery Monitoring:** Reads onboard LiPo voltage via GPIO 2 (ADC).
- **Protocol:** Transmits `vBatt` (scaled x10) to the Cart via the `InputState` payload for UI rendering (Signal Icon Colors).

## 3. Todo
- [ ] Enclosure design (Handheld).
- [ ] Deep Sleep mode implementation (Wake on button press).
