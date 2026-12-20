# Lab 10 Power

We powered the board through VSYS at 5.00 V and used a generic red LED on a breadboard with a 1 kΩ series resistor.

| Activity | Condition | Current (mA) | Power at 5.00 V (mW) |
| --- | --- | ---: | ---: |
| `sleep_ms()` blink | LED off | 18.4 | 92.0 |
| `sleep_ms()` blink | LED on | 19.1 | 95.5 |
| FreeRTOS blink task | LED off | 21.5 | 107.5 |
| FreeRTOS blink task | LED on | 22.4 | 112.0 |
| GPIO interrupt with `__wfi()` | At rest | 18.04 | 90.20 |
| GPIO interrupt with `__wfi()` | 1 kHz input | 19.57 | 97.85 |
| GPIO interrupt with `__wfi()` | 50 kHz input | 20.47 | 102.35 |
| GPIO interrupt with `__wfi()` | 500 kHz input | 22.8 | 114.0 |
| GPIO interrupt with `__wfi()` | 1 MHz input | 22.78 | 113.90 |
| Busy loop | Continuous execution | 21.29 | 106.45 |
| Sleep demo | Awake | 17.80 | 89.00 |
| Sleep demo | Asleep | 1.27 | 6.35 |
| Dormant demo | Awake | 17.78 | 88.90 |
| Dormant demo | Dormant | 0.82 | 4.10 |
