# Golf Cart Remote (ESP32-C3)

A lightweight, screen-less handheld remote control for the Golf Trundler, utilizing a long-range ESP-NOW wireless link.

## Key Features
*   **"Dumb" Input Architecture:** The remote simply transmits button states and battery telemetry. All complex logic (ramping, mixing, cruise control) is handled by the Cart Controller.
*   **Reverse Override:** The remote allows full reverse capabilities (-10 to 20 speed levels), overriding the Cart's local forward-only restriction.
*   **Battery Telemetry:** Uses a TP4056 and resistor divider to monitor its own LiPo battery and sends the voltage to the Cart to drive the UI "Signal" indicator.

## Controls
*   **FWD/REV:** Increment/Decrement speed level.
*   **LEFT/RIGHT:** Tank-steer bias.
*   **STOP:** Toggle Drive/Park (Resets speed to 0 if reversing).

## Finalized Wiring (ESP32-C3 SuperMini 16-Pin)
*All buttons connect between the GPIO pin and **GND***.

| Component | Pin | Action / Notes |
| :--- | :--- | :--- |
| **FWD Button** | **GPIO 10** | Neutral Pin |
| **REV Button** | **GPIO 5** | **MOVED** (Safe Boot Pin) |
| **LEFT Button** | **GPIO 6** | Neutral Pin |
| **RIGHT Button**| **GPIO 7** | Neutral Pin |
| **STOP Button** | **GPIO 1** | Neutral Pin |
| **TP4056 B+** | **GPIO 2** | Via 100k/100k Resistor Divider |

## How to Flash
1.  Install **PlatformIO**.
2.  Open this folder.
3.  Ensure the `cartAddress` in `src/main.cpp` matches your Cart Controller's MAC.
4.  Run `pio run -t upload`.
