# 4 Legged Spider (with a face)

A 12 cm 3D printed spider robot. Eight MG90S servos, an ESP32 and a small
OLED screen that works as the face.

## Where it starts

The body, the legs and the servo brackets come from the public domain model
**"Quad Robotic Spider Robot 8-DOF"** by Rupesh Thakur. That model gives a
solid mechanical base: eight servos, four legs, a clean two part body.

This project keeps that base and changes the parts that were weak or missing.

## What is different

| Change | Why |
|---|---|
| OLED window and raised bezel in the cover | The original has two plastic eyes. A real screen gives the robot a face that can show state |
| Four vent slots at the rear of the cover | The ESP32 and the buck converter sit under the cover. The original shell is closed |
| Eight side slots in the cover walls | Air moves through the body instead of only around it |
| Separate 2S battery, BMS and switch | The original has no power section and no on/off switch |
| ESP32 drives the servos directly | No servo driver board. Fewer parts, fewer wires |
| PS5 controller control and a walking gait | The original is a static model |

The bezel is 26 x 16 mm inside a 30.4 x 30.4 mm pocket and stands 1.2 mm above
the shell. The screen module sits inside the shell and presses against the
1 mm ledge around the window, so the glass is flush and nothing sticks out.

## Screen mounting

The inside of the cover is curved: it drops about 1.6 mm from the window rim to
the corner of the module. A flat board would rock on that face, so the module is
bedded on 2 mm foam tape around the window. The tape takes up the curve, holds
the glass about 1 mm behind the ledge and seals the opening.

## Print

- 37 parts on one 220 x 220 mm bed (86.9 cm3, about 108 g PLA)
- 0.2 mm layers, 3 walls, 20 % infill
- Overhang area is about 45 cm2, all on the cover and the bottom shell. Use tree
  supports there. The four leg brackets have 0.75 cm2 each and need none
- The cover prints open side down

## Space inside

The open bay under the cover measures about 36 x 60 x 35 mm. The ESP32, the
buck converter and the BMS go there. The 2S pack fits standing in the bay, or
straps under the belly if the wires need the room.

## Electronics

| Part | Note |
|---|---|
| 8 x MG90S | 2.2 kg.cm, metal output gear |
| ESP32 38-pin | drives all eight servos, no driver board |
| MP1584 | 7.4 V pack down to 5.0 V |
| 2S 18650 + 6 A BMS | 7.4 V, protected |
| 0.96 in OLED, I2C | SSD1306, 128 x 64 |
| 680 uF | on the 5 V rail, near the servos |

Servo signals: GPIO 13, 12, 14, 27, 26, 25, 33, 32.
Screen: SDA 21, SCL 22.

## Gait

A crawl. The two left feet step through the air one after the other, rear
first, while the body stands still. Then all four feet stay down and push the
body ahead together. The right side does the same. The robot always has three
feet down. To turn, the legs of one side walk forward and the others back.

## Files

| File | What |
|---|---|
| `print_plate.stl` | all printed parts in one file |
| `v4_02_cover.stl` | the cover with bezel, vents and side slots |
| `make_v4.py` | script that builds the cover from the base model |
| `bom.csv` | bill of materials with links |
| `wiring.svg` | wiring diagram |
| `firmware/quadruped/quadruped.ino` | ESP32 firmware |

## Credit

Base model: "Quad Robotic Spider Robot 8-DOF" by Rupesh Thakur, public domain.
Source: https://github.com/Rupesh6786/Jason_mini_quadruped_spider_V1.0
