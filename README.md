# Piezo Tile Energy Monitor

Arduino Uno project for 6 piezoelectric tiles. It counts steps, shows the momentary voltage produced by each step, estimates energy stored in a capacitor, and flashes a red LED for each step.

## Features

- 6 piezo tile inputs
- Total step counter
- Moment voltage from each tile
- Strongest tile detection
- Storage capacitor voltage reading
- Capacitor energy calculation: `E = 1/2 C V^2`
- Red LED pulse for every detected step
- Serial Monitor output
- Optional 16x2 I2C LCD support

## Hardware

- Arduino Uno
- 6 piezoelectric tiles/discs/modules
- CD4051 or 74HC4051 analog multiplexer
- Red LED
- 220 ohm LED resistor
- Storage capacitor, for example 4700 uF
- Resistors for voltage dividers
- Diodes/bridge rectifiers
- 5.1V zener diodes or clamp protection
- Breadboard/jumper wires

## Important Safety Warning

Piezo tiles can produce voltage spikes much higher than 5V. Do **not** connect piezo wires directly to Arduino analog pins.

Use a protection circuit:

```text
Piezo tile
→ rectifier / diode bridge
→ voltage divider
→ 5.1V zener clamp
→ multiplexer channel
→ Arduino A0
```

## Pin Mapping

| Component | Arduino Pin |
|---|---|
| 4051 SIG / OUT | A0 |
| 4051 S0 | D2 |
| 4051 S1 | D3 |
| 4051 S2 | D4 |
| Red LED | D8 |
| Piezo Tile 1 | MUX Channel 0 |
| Piezo Tile 2 | MUX Channel 1 |
| Piezo Tile 3 | MUX Channel 2 |
| Piezo Tile 4 | MUX Channel 3 |
| Piezo Tile 5 | MUX Channel 4 |
| Piezo Tile 6 | MUX Channel 5 |
| Capacitor monitor | MUX Channel 6 |

## Why a Multiplexer Is Needed

Arduino Uno has 6 analog pins, but this project needs to read 7 analog signals:

- 6 piezo tiles
- 1 capacitor voltage

So a CD4051/74HC4051 multiplexer is used.

## Setup

1. Open Arduino IDE.
2. Open `Arduino/PiezoTileEnergyMonitor/PiezoTileEnergyMonitor.ino`.
3. Select board: Arduino Uno.
4. Select your COM port.
5. Upload.
6. Open Serial Monitor at 9600 baud.
7. Step on a tile and observe output.

## Sample Output

```text
----------- STEP DETECTED -----------
Total steps: 12
Strongest tile: Tile 3 | Moment voltage: 2.64 V
Peak voltage from each tile during this step:
Tile 1: 0.31 V
Tile 2: 0.45 V
Tile 3: 2.64 V
Tile 4: 0.22 V
Tile 5: 0.18 V
Tile 6: 0.40 V
Storage capacitor voltage: 4.21 V
Energy stored in capacitor: 0.041665 J
-------------------------------------
```

## Future Improvements

- OLED/LCD display
- SD card data logging
- Bluetooth/Wi-Fi dashboard
- Better energy harvesting circuit
- Graphs in Python
- Calibration mode for each tile
