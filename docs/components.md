# Components and pin mapping

| Component | ESP32 | Arduino Uno | Purpose |
|---|---:|---:|---|
| Potentiometer signal | GPIO 35 | A1 | Analogue input for ADC test mode |
| DHT22 data | GPIO 4 | D2 | Temperature and humidity |
| Red LED | GPIO 25 | D9 | Alarm indicator |
| Green LED | GPIO 26 | D8 | Periodic transmit indicator |
| Potentiometer supply | 3V3 | 5V | Power |
| DHT22 supply | 3V3 | 5V | Power |
| LED series resistors | 220 Ω | 220 Ω | Current limiting |

Exact connections and component positions are stored in the Wokwi `diagram.json` files under `hardware/`.
