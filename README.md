# 4 Legged Spider (with a face)

A 12 cm 3D printed spider robot. Eight MG90S servos, an ESP32 and a 0.96 inch
OLED that works as the face.

The robot walks on four legs. You drive it with a PS5 controller over
Bluetooth. The screen blinks and looks the way the robot walks.

## Where this starts

The body, the legs and the servo brackets come from the public domain model
**"Quad Robotic Spider Robot 8-DOF"** by Rupesh Thakur. That model gives a
solid mechanical base and I did not want to rebuild working geometry.

Everything below is my work on top of it.

## What I changed

| Change | Why |
|---|---|
| OLED window and raised bezel in the cover | The original has two plastic eyes. A real screen gives the robot a face that shows state |
| Four vent slots at the rear of the cover | The ESP32 and the buck converter sit under a closed shell |
| Eight side slots in the cover walls | Air moves through the body |
| 2S battery, BMS and switch | The original has no power section and no on/off switch |
| ESP32 drives the servos directly | No servo driver board, fewer wires |
| Firmware: walking gait, PS5 control, face | The original is a static model |

The bezel is 26 x 16 mm inside a 30.4 x 30.4 mm pocket and stands 1.2 mm above
the shell. The screen sits inside the shell and presses against the 1 mm ledge
around the window, so the glass is flush and nothing sticks out.

## Specs

| | |
|---|---|
| Size | 142 x 99 x 74 mm, legs out |
| Printed parts | 38 on one 220 x 220 mm bed |
| Plastic | 108 cm3, about 134 g PLA |
| Servos | 8 x MG90S, 2.2 kg.cm |
| Power | 2S 18650, 7.4 V, 6 A BMS, MP1584 to 5.0 V |
| Control | PS5 DualSense over Bluetooth, ESP32 |

## Build

1. Print `stl/print_plate.stl`. 0.2 mm layers, 3 walls, 20 % infill. Tree supports on the cover and the bottom shell; the leg brackets need none.
2. Set the MP1584 to 5.0 V with a meter before anything is plugged in.
3. Bed the screen on 2 mm foam tape around the window, then wire it as in `wiring.svg`.
4. Flash `firmware/quadruped/quadruped.ino` with the `esp32_bluepad32` board package. Libraries: ESP32Servo, Adafruit SSD1306, Adafruit GFX.
5. Hold PS and Create on the controller until the light bar flashes. The robot finds it.
6. Trim each servo with `HIP_TRIM` and `KNEE_TRIM` until the robot stands level.

## Files

| Path | What |
|---|---|
| `stl/print_plate.stl` | every printed part in one file |
| `stl/5xbatterytray.stl` | battery tray for the 2S pack, straps under the belly |
| `stl/v4_02_cover.stl` | the cover alone |
| `bom.csv` | bill of materials with links |
| `wiring.svg` | wiring diagram |
| `firmware/` | ESP32 firmware and setup notes |
| `design/DESIGN.md` | design notes |

## Credit and license

Base model: "Quad Robotic Spider Robot 8-DOF" by Rupesh Thakur, released as
public domain.
Source: https://github.com/Rupesh6786/Jason_mini_quadruped_spider_V1.0

The changes in this repository (cover, bezel, vents, electronics, firmware)
are mine and are released under CC BY 4.0.
