# ADC and sensor calculations

The firmware models an analogue temperature sensor using:

`V = 0.5 + 0.01T`

Therefore:

`T = (V - 0.5) / 0.01`

ADC code is converted to voltage using:

`V = code × VREF / ADC_MAX`

The firmware uses `ADC_MAX = 2^N - 1`.

## ESP32
- ADC resolution: 12-bit
- ADC codes: 0 to 4095
- Reference used in the sketch: 3.3 V
- Voltage step: `3.3 / 4095 = 0.0008059 V/count`
- Equivalent temperature step: `0.0008059 / 0.01 = 0.08059 °C/count`

## Arduino Uno
- ADC resolution: 10-bit
- ADC codes: 0 to 1023
- Reference used in the sketch: 5.0 V
- Voltage step: `5.0 / 1023 = 0.0048876 V/count`
- Equivalent temperature step: `0.0048876 / 0.01 = 0.48876 °C/count`

These are ideal step-size calculations from the constants in the supplied sketches. They do not include ADC nonlinearity, noise, sensor tolerance, or reference-voltage error.
