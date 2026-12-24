# System architecture

## Application
Smart-building environmental monitoring and energy awareness: a room node reads temperature and relative humidity, checks a temperature threshold, and reports readings or state changes through serial output as a demonstration of IoT payload design.

## Node components
- **Controller:** ESP32 DevKit or Arduino Uno.
- **Environmental sensor:** DHT22.
- **Analogue test input:** potentiometer, used to emulate analogue sensor voltage for ADC verification.
- **Indicators:** red LED for alarm state and green LED for periodic transmission.
- **Output:** serial monitor at 115200 baud.

## Processing and communication
1. The controller samples the DHT22 for temperature and humidity in periodic mode.
2. Periodic mode formats readings into JSON containing node ID, temperature, humidity, and reporting interval.
3. Event mode checks temperature every 2 seconds and reports only when the alarm state changes.
4. ADC mode reads the potentiometer every 250 ms, converts ADC code to voltage, then converts voltage to temperature using the configured linear sensor model.
5. The red LED indicates the alarm; the green LED briefly indicates a periodic transmission.

The supplied firmware demonstrates sensing, local processing, alarm logic, payload formatting, and serial reporting. The supplied sketches do not implement Wi-Fi, MQTT, or a cloud connection; those are not claimed as completed features.
