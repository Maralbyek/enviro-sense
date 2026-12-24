# Simulation test evidence

The supplied Wokwi screenshots cover ESP32 ADC, ESP32 periodic mode, ESP32 event mode, and Arduino Uno ADC mode.

## ESP32 periodic mode
- JSON example: `{"id":"s2280","t":26.0,"h":65.0,"p":20}`
- Payload length shown: 39 characters.
- Messages appear at approximately 20-second intervals after the initial message.

## ESP32 event mode
The screenshot shows:
- `EVENT#1 ALARM ON  t=26.0`
- `EVENT#2 ALARM OFF t=9.4`
- `EVENT#3 ALARM ON  t=46.2`

## ADC mode
The ESP32 screenshot shows ADC code, voltage, and calculated temperature. Example visible values include code 1045, 0.842 V, 34.21 °C (ALARM), and code 668, 0.538 V, 3.83 °C.

The Uno screenshot also shows ADC code, voltage, and calculated temperature. An example visible value is code 311, 1.520 V, 102.00 °C (ALARM).

These are simulation observations from the supplied screenshots, not independent hardware measurements.
