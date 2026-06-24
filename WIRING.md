# Wiring Guide

## Multiplexer Wiring

| 4051 Pin / Function | Arduino |
|---|---|
| SIG / Z / Common Output | A0 |
| S0 | D2 |
| S1 | D3 |
| S2 | D4 |
| VCC | 5V |
| GND | GND |
| EN / INH | GND |

## Channel Wiring

| Signal | 4051 Channel |
|---|---|
| Piezo Tile 1 protected output | CH0 |
| Piezo Tile 2 protected output | CH1 |
| Piezo Tile 3 protected output | CH2 |
| Piezo Tile 4 protected output | CH3 |
| Piezo Tile 5 protected output | CH4 |
| Piezo Tile 6 protected output | CH5 |
| Capacitor voltage divider output | CH6 |

## Red LED

| LED Part | Connection |
|---|---|
| Anode/long leg | D8 through 220 ohm resistor |
| Cathode/short leg | GND |

## Capacitor Voltage Divider Example

```text
Capacitor positive
→ Rtop 220k
→ measurement point to MUX CH6
→ Rbottom 47k
→ GND
```

Divider ratio:

```text
(220k + 47k) / 47k = 5.68
```

So in code:

```cpp
const float CAP_DIVIDER_RATIO = 5.68;
```

## Common Ground

Arduino GND, multiplexer GND, capacitor negative, and protection circuit GND must be connected together.
