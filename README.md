# Ultrasonic Distance Alarm

A parking-sensor-style proximity alarm: an **HC-SR04** measures distance 10 times per second, an **RGB LED** shows four distance zones, and a **buzzer** sounds when an object gets too close.

![Wiring](docs/wiring.png)

## How it works
The HC-SR04 sends a 40 kHz ultrasonic burst when its TRIG pin gets a 10 µs pulse, then holds ECHO high for as long as the sound takes to travel to the object and back.

```
distance [cm] = echo_time [µs] × 0.0343 cm/µs ÷ 2
                                  └ speed of sound (343 m/s)   └ round trip
```

| Zone | Distance | LED | Buzzer |
|---|---|---|---|
| Safe | > 100 cm (or no echo) | 🟢 green | off |
| Caution | 50 – 100 cm | 🟡 yellow | off |
| Danger | 20 – 50 cm | 🟠 orange | off |
| Alarm | < 20 cm | 🔴 red | 1 kHz tone |

The zone limits are constants at the top of the sketch (`GUVENLI_CM`, `DIKKAT_CM`, `TEHLIKE_CM`).

## Hardware
| Part | Pin |
|---|---|
| Arduino Uno R3 | — |
| HC-SR04 ultrasonic sensor | TRIG → D9, ECHO → D10 |
| RGB LED module (common cathode) | R → D3, G → D5, B → D6 |
| Buzzer | D8 |

All VCC → 5V, all GND common.

## Build it
1. Wire as in the diagram above.
2. Open `ultrasonik_alarm/ultrasonik_alarm.ino` in the Arduino IDE (no extra libraries needed).
3. Select *Arduino Uno*, upload, and open the Serial Monitor at 9600 baud to see live distance readings.

## Engineering notes
- **Echo timeout.** `pulseIn()` waits up to **1 second** by default. With no object in range it would freeze the loop and return 0 — which the code would read as "0 cm" and sound a false alarm. The sketch uses a 30 ms timeout (≈ 5 m round trip, beyond the sensor's ~4 m range) and treats "no echo" as safe.
- **Timer conflict.** `tone()` uses Timer2, which disables PWM on D3 and D11. The red channel sits on D3 but is only ever fully on or off (`analogWrite` 0/255 maps to plain digital output), so it still works. Intermediate red shades would need a pin on Timer0/Timer1 (D5, D6, D9, D10).
- **Accuracy.** Speed of sound changes ~0.6 m/s per °C; at 20 °C vs. 30 °C the reading differs by ~1.7 %. Good enough for a proximity alarm; a temperature sensor could compensate.

## Repository layout
```
ultrasonik_alarm/   Arduino sketch
docs/               wiring diagram (PNG/SVG) + generator script (wiring.py)
kicad/              original KiCad 10 project
```
> The KiCad schematic was my first KiCad design and has some wiring that doesn't match the final code (TRIG/RGB nets). **The wiring diagram in `docs/` matches the code and is the reference.**

## Possible improvements
- Beep rate that speeds up as the object gets closer (like a car parking sensor)
- Median filter over the last 5 readings to reject spikes
- Distance on a 16×2 I2C LCD or a TM1637 4-digit display

## License
[MIT](LICENSE)
