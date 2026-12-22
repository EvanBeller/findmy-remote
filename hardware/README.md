# Hardware

## Parts

| Part | Quantity | Notes |
|---|:---:|---|
| Waveshare ESP32-C6-Pico family board | 1 | The case is designed around a 54 × 28 mm board |
| Momentary metal push button, 19 mm | 1 | Two terminals |
| Two-AAA battery holder with switch | 1 | About 3.0 V when switched on |
| AAA cells | 2 | |
| 3 mm LEDs: green, blue, red | 1 each | |
| Resistors for the LEDs | 3 | Choose values for your LEDs |
| Bolts and nuts | 3 each | A 1-inch bolt model is included with the case files |
| Hookup wire | As needed | |
| 3D-printed case | 1 | See [Enclosure](../enclosure/README.md) |

## Wiring

| Connection | ESP32 pin | Details |
|---|---|---|
| Button | GPIO2 and GND | Uses the internal pull-up, so a press reads low |
| Blue LED | GPIO6 | Through a resistor to GND |
| Red LED | GPIO14 | Through a resistor to GND |
| Green LED | GPIO20 | Through a resistor to GND |
| Battery positive (red) | VSYS | |
| Battery negative (black) | GND | |

Every LED needs its own resistor. The firmware drives the LED pins high to turn them on.

## Check before closing the case

1. With the battery holder disconnected, measure about 3.0 V when it is on and 0 V when it is off.
2. Confirm the polarity before soldering it to VSYS and GND.
3. Test the button and all three lights over USB.
4. Repeat the test on batteries, including a full Wi-Fi connection.

The original resistor values were not recorded, and there is no formal schematic yet.
