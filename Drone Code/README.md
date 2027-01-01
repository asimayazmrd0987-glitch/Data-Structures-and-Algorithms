# BenchMonitor

A USB-powered motion readout for the Arduino UNO R4 Minima. It shows acceleration, angular velocity, stationary tilt and chip temperature on the OLED and in Serial Monitor. It does not drive actuators.

## Parts

- Arduino UNO R4 Minima and a USB-C data cable
- Adafruit MPU-6050 6-DoF breakout, product 3886
- Adafruit 0.96-inch 128 × 64 SSD1306 OLED, product 326, STEMMA QT revision with automatic reset and default I²C configuration
- Breadboard, jumper wires and soldered pin headers for the modules, or compatible breakout cables

## Wire with USB unplugged

![Four shared connections](Wiring.png)

Use one connected group of five breadboard holes for each line. On a typical breadboard, A–E of a numbered row are connected, and the center gap separates them from F–J. For example, connect the three 5V/Vin wires in A1, B1 and C1. Use separate rows for the other three connections.

| Example row | UNO R4 Minima | MPU-6050 | SSD1306 |
|---|---|---|---|
| 1 | 5V | Vin | Vin |
| 2 | GND | GND | GND |
| 3 | A4 / SDA | SDA | Data / SDA |
| 4 | A5 / SCL | SCL | Clk / SCL |

Use the UNO **5V** pin to power both breakout **Vin** pins. Leave UNO VIN and module 3Vo pins unconnected. The A4 and A5 pins duplicate the UNO's SDA and SCL header pair. Use one pair only. Leave all other module pins open, including AD0 and RST. No extra pull-ups are needed with the specified boards.

**Check the exact parts before powering up.** These Adafruit boards accept 5V power and 5V I²C logic. Other modules may require 3.3V power and logic-level conversion. Earlier OLED revisions may need different jumpers and a reset wire. An SPI-only display or SH1106 controller needs different wiring or code.

## Upload

1. Extract the ZIP. In Arduino IDE 2, open BenchMonitor/BenchMonitor.ino and keep the sketch in its matching folder.
2. In Boards Manager install **Arduino UNO R4 Boards** by Arduino.
3. In Library Manager install **Adafruit MPU6050** and **Adafruit SSD1306**. Accept all dependencies. Make sure **Adafruit BusIO**, **Adafruit Unified Sensor** and **Adafruit GFX Library** are installed.
4. Check for shorts, then connect USB. Select **Arduino UNO R4 Minima** and the connected port. Click **Upload**.
5. The display briefly shows both detected addresses. Open Serial Monitor at **115200 baud** to see text readings and diagnostics. To repeat startup, press RESET.

## First test

| Test | Expected result |
|---|---|
| Rest the sensor flat, component side up | Z acceleration near +9.8 m/s², X and Y near zero, tilt near 0° |
| Hold the sensor on its edge | Tilt near 90° when still |
| Turn the sensor upside down | Tilt near 180° when still |
| Rotate gently, then stop | Gyro readings change during rotation and settle near zero afterward |

The accelerometer includes gravity in the stationary reading. Tilt is the inclination of the sensor’s +Z axis from vertical. It is only meaningful while still. A magnitude check can flag some motion, but translation may still distort tilt. The temperature is the sensor chip temperature. Gyro offsets and small nonzero readings at rest are normal. The display refreshes several times a second.

## Troubleshooting

- **Blank OLED** — Check Serial Monitor. The sketch looks for 0x3C and 0x3D. Confirm that the display is in I²C mode, that Data connects to A4 and Clk to A5, and that the module is the automatic-reset SSD1306 version.
- **MPU-6050 not found** — Confirm Vin, GND and the two signal wires. The program checks 0x68 and 0x69. An address response alone cannot confirm the chip model.
- **Init failed** — Check the module type and library versions. The sketch stops on a detected fault. Unplug USB before rewiring and power up again.
- **No serial output** — Confirm the port, data cable and baud rate. If the board is unresponsive, disconnect USB and inspect for shorted or reversed wires.

## Verification and references

Compiled for arduino:renesas_uno:minima with Arduino CLI 1.3.1 and Arduino UNO R4 Boards 1.6.0. Library versions were Adafruit MPU6050 2.2.9, SSD1306 2.5.18, GFX Library 2.0.1, BusIO 1.17.4 and Unified Sensor 1.2.0. The circuit has not been tested with physical hardware.

- [Arduino UNO R4 Minima pinout](https://docs.arduino.cc/resources/pinouts/ABX00080-full-pinout.pdf)
- [Adafruit MPU-6050 pinout](https://learn.adafruit.com/mpu6050-6-dof-accelerometer-and-gyro/pinouts)
- [Adafruit product 326 revision notes](https://www.adafruit.com/product/326)
- [Adafruit 128 × 64 OLED wiring](https://learn.adafruit.com/monochrome-oled-breakouts/wiring-128x64-oleds)
