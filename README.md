# Golf Cart Remote

Handheld remote control for the Golf Trundler, featuring a color display and long-range ESP-NOW wireless link.

## Key Features
*   **Telemetry Dashboard:** See what the cart is doing (Amps, Voltage, Speed) in real-time.
*   **Mode Awareness:** Knows if someone is manually pushing the cart and displays their set speed.
*   **Smooth Control:** Implements acceleration ramping for jerky-free driving.

## Controls
*   **FWD/REV:** Accelerate/Decelerate.
*   **LEFT/RIGHT:** Steer.
*   **STOP:** Soft Stop / Coast Toggle.

## Wiring (See `wiring.txt` for full details)
*   **Display:** SPI (SCK=18, MOSI=23, CS=5, DC=2, RST=4).
*   **Buttons:** GPIO 12/13/14/27/26.

## How to Flash
1.  Install **PlatformIO**.
2.  Open this folder.
3.  Run `pio run -t upload`.
