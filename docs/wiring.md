# Wiring

## Parts

- DFRobot FireBeetle 2 ESP32-E (DFR0654), with headers if you want a solder-free build
- Waveshare 7.5" e-paper V2 (800×480, B/W) or Good Display GDEY075T7
- DESPI-C02 adapter board
- 3× AA battery holder
- Low-quiescent 3.3 V buck converter (quiescent < 10 µA)
- 8× female-to-female jumper wires

## DESPI-C02 to FireBeetle 2 ESP32-E

| DESPI-C02 | FireBeetle 2 ESP32-E | Notes |
|---|---|---|
| BUSY | GPIO 14 | Required — the driver waits on BUSY between commands |
| RES | GPIO 21 | Reset |
| D/C | GPIO 22 | Data / Command |
| CS | GPIO 13 | Chip select |
| SCK | GPIO 18 | SPI clock |
| SDI | GPIO 23 | SPI MOSI |
| GND | GND | Common ground |
| 3.3V | 3V3 | From the buck converter, not from USB while on battery |

The e-paper panel connects to the DESPI-C02 with its flat ribbon cable.
Lift the black lever on the connector, slide the ribbon in, press the lever down firmly.

**DESPI-C02 switch: set RESE to 0.47.** The display will not work without this.

If you use a Waveshare HAT instead (not recommended): Display Config to **B**, Interface Config to **0**. Rev 2.3 has an extra PWR pin — connect it to 3.3 V.

## Power — 3× AA

```
3× AA (4.5 V) ──> buck converter (3.3 V out) ──> FireBeetle 3V3 + GND
```

- Do not connect 4.5 V to the FireBeetle 3V3 pin directly.
- Do not power the DESPI-C02 from 5 V. It is a 3.3 V part.
- The FireBeetle's JST LiPo connector is not used in this build. Leave it empty.
- JST-PH 2.0 polarity is not standardised on all batteries — not relevant here since no LiPo is used, but check polarity if you ever switch to one.

## Low-power checklist

- [ ] Cut the FireBeetle low-power pad (disconnects the RGB LED on battery, ~500 µA saved, sleep ~13 µA)
- [ ] No power LED added
- [ ] Buck quiescent current < 10 µA
- [ ] `display.hibernate()` is called before deep sleep (already in `src/main.cpp`)
- [ ] Panel is the B/W version, not red or 7-color (slower refresh = more wake time)
