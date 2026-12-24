# EnviroSense

A CDE2243 Internet of Things project demonstrating smart-building environmental monitoring using **ESP32** and **Arduino Uno** simulations.

The room node reads temperature and humidity with a DHT22, evaluates a configurable temperature alarm with hysteresis, and demonstrates ADC conversion, periodic JSON reporting, and event-driven alarm reporting.

## Project parameters
- Student parameter suffix: `2280`
- Temperature threshold: `26.0 °C`
- Hysteresis: `0.5 °C`
- Periodic reporting interval: `20 seconds`

## Repository structure
- `firmware/esp32/main.ino` — ESP32 firmware
- `firmware/arduino-uno/main.ino` — Arduino Uno firmware
- `hardware/` — Wokwi circuit diagrams and library lists for both boards
- `simulation/wokwi-links.md` — simulation URLs and board identification
- `docs/` — architecture, pin mapping, and calculations
- `results/test-evidence.md` — summary of supplied simulation evidence
- `screenshots/` — original simulation screenshots

## Operating modes
Change the `MODE` definition in the relevant sketch:
- `MODE_ADC` — reads the potentiometer, converts ADC code to voltage and modelled temperature, and indicates threshold alarm.
- `MODE_PERIODIC` — reads DHT22 temperature/humidity and emits a JSON payload every 20 seconds.
- `MODE_EVENT` — checks temperature every 2 seconds and emits a message only when the alarm state changes.

The ESP32 original defaults to periodic mode; the Arduino Uno original defaults to ADC mode.

## Important scope note
The supplied sketches demonstrate sensing, local alarm logic, JSON payload formatting, and serial output in Wokwi. They do **not** currently implement Wi-Fi, MQTT, or cloud dashboard transmission. These are future extensions, not completed functionality.
