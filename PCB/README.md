# Neo Desk Bot hardware

Main board and 3D-printed body for the desk bot. The pins match the existing firmware, so no pin changes are needed.

![Body](images/enclosure.png)
![Board](images/pcb-3d.png)
![Layer by layer](images/layer-by-layer.gif)

## Status

Design v1.0. **It has not been built yet.** KiCad's electrical and layout checks report 0 issues, the board matches the schematic, and the printed parts were checked in 3D against the board model. Order a small batch first, and check the first board's 3.3 V supply before connecting anything else.

## Files

| Path | What it is |
|---|---|
| `neo-desk-bot.kicad_pro` | KiCad 9 project (schematic and board) |
| `neo-desk-bot-schematic.pdf` | Schematic to read without KiCad |
| `fab/neo-desk-bot-gerbers.zip` | Upload this to the PCB manufacturer |
| `fab/neo-desk-bot-bom.csv` | Parts list |
| `fab/neo-desk-bot-positions.csv` | Part positions for machine assembly |
| `fab/neo-desk-bot.step` | 3D model of the board |
| `enclosure/*.stl`, `*.step` | Printable parts, and editable versions |

## Ordering the board

2 layers, 1.6 mm, 1 oz copper. Smallest track and gap 0.15 mm, smallest drill 0.3 mm.

KiCad has no 3D model for a few parts (such as the USB-C socket). The simple shapes in `3dmodels/` stand in for them in the pictures and the STEP file. They show size and position only.

## Connections

| Connector | Goes to |
|---|---|
| J1 | USB-C, power and programming |
| J2 | GC9A01 screen: 3V3, GND, SCL (12), SDA (11), CS (10), DC (9), RST (14) |
| J3 | GY-521 (MPU6050) plugs in here: 5V, GND, SCL (7), SDA (6), rest unused |
| J4 | 12 mm push button on top of the head (same as BOOT) |
| J5 | Serial debug: 3V3, TX, RX, GND |

**Match the names, not the position.** Screen modules are sold with different pin orders. Use a 7-wire cable and connect each pin by its printed name. Check the GY-521 pin order the same way before plugging it in.

## Firmware notes

- The board uses the ESP32-S3's own USB. To see `Serial` output over USB-C, add `-D ARDUINO_USB_CDC_ON_BOOT=1` to `build_flags`. Without it, output only appears on J5.
- If the first upload is not detected, hold BOOT, tap RESET, then release BOOT.
- If tilt directions are wrong, adjust `ROT_OFFSET` and the `TILT_*` settings in `src/main.cpp`.

## Printing and assembly

PLA or PETG, 0.2 mm layers, 3 walls, 15 to 20 % infill. The files are already turned the right way up. Print the head front face down; its side openings are short bridges.

You need M3 self-tapping screws: 4 x 6 mm (board), 4 x 12 mm (back), 4 x 8 mm (screen clamp), 4 x 12 mm (stand).

1. Screw the stand to the head from the inside.
2. Put the screen's round glass into the recess and hold it with the clamp. Tighten gently.
3. Fit the button and connect it to J4.
4. Screw the board to the back cover, plug in the sensor and screen cable, and close the back.

**Measure your screen first.** The recess is 36.6 mm for glass of about 35.6 mm.
