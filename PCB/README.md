# Neo Desk Bot hardware

Main board and 3D-printed body for the desk bot. The pins match the existing firmware, so no pin changes are needed.

![Body](images/enclosure.png)
![Board](images/pcb-3d.png)
![Layer by layer](images/layer-by-layer.gif)

## Status

Design v1.1. **It has not been built yet.** KiCad's electrical and layout checks report 0 issues and the board matches the schematic. Heat, electrical noise and radio range have not been measured. Order a small batch first, and follow "First power-up" below.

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

Notes for assembly:

- Do not swap the 3.3 V regulator (U3, `TLV1117LV33`) for an AMS1117. The AMS1117 is not specified for the ceramic output capacitor used here.
- The 10 uF tantalum capacitor next to U3 is polarized. Its resistance absorbs the voltage spike when USB is plugged in, so do not replace it with a ceramic one.
- The pad under the ESP32-S3 has open 0.3 mm vias. Ask the assembler to check the solder paste for it.
- Check the parts list against stock before ordering. Pin headers and terminals have no fixed part number where any standard 2.54 mm part fits.

KiCad has no 3D model for a few parts (such as the USB-C socket). The simple shapes in `3dmodels/` stand in for them in the pictures and the STEP file. They show size and position only.

## First power-up

1. Before power, measure between 3V3 and GND with a multimeter. It must not be a short.
2. Power the board from USB with nothing else connected. Use a supply with a current limit of about 0.5 A if you have one.
3. Check for 3.2 to 3.4 V on 3V3, and that no part gets hot.
4. Do the GY-521 check below, then connect the screen and sensor.

## Connections

| Connector | Goes to |
|---|---|
| J1 | USB-C, power and programming |
| J2 | GC9A01 screen: 3V3, GND, SCL (12), SDA (11), CS (10), DC (9), RST (14) |
| J3 | GY-521 (MPU6050) plugs in here: VCC, GND, SCL (7), SDA (6), rest unused |
| J4 | 12 mm push button on top of the head (same as BOOT) |
| J5 | Serial debug: 3V3, TX, RX, GND |

**Match the names, not the position.** Screen modules are sold with different pin orders. Use a 7-wire cable and connect each pin by its printed name. Check the GY-521 pin order the same way before plugging it in.

## Check the GY-521 before plugging it in

The ESP32-S3 pins allow 3.3 V at most. JP1 sets the sensor's supply, and it is set to **3.3 V**, which keeps SDA and SCL safe on any GY-521.

Some modules lose too much voltage in their own regulator to run from 3.3 V. If yours is not detected:

1. Power the module from 5 V on its own, and measure SDA and SCL against its GND.
2. Only if both stay at or below 3.3 V, cut the small track between the 3V3 and middle pads of JP1, and join the middle and 5V pads with solder.

Never join all three pads.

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
