/*
  CDE2243 Internet of Things - Assignment (CLO2)
  Virtual IoT Architecture-Technology Verification Challenge
  Smart-Building Environmental Monitoring and Energy Awareness System - room node
*/

#include <DHT.h>
#include <string.h>

// ===================== 1. YOUR PARAMETERS =====================
const char* STUDENT_ID4 = "2280";
const float T_TH = 26.0;
const float HYST = 0.5;
const unsigned long T_INTERVAL_S = 20;

// ===================== 2. TEST MODE =====================
#define MODE_ADC      1
#define MODE_PERIODIC 2
#define MODE_EVENT    3

#ifndef MODE
#define MODE MODE_PERIODIC
#endif

// ===================== 3. BOARD SETTINGS =====================
#if defined(ESP32)
const char* BOARD = "ESP32";
const int PIN_POT = 35, PIN_DHT = 4, PIN_RED = 25, PIN_GREEN = 26;
const float VREF = 3.3;
const int ADC_MAX = 4095;
#else
const char* BOARD = "UNO";
const int PIN_POT = A1, PIN_DHT = 2, PIN_RED = 9, PIN_GREEN = 8;
const float VREF = 5.0;
const int ADC_MAX = 1023;
#endif

// Analogue sensor model: V = 0.5 + 0.01 * T
const float SENSOR_V0 = 0.5;
const float SENSOR_SLOPE = 0.01;

DHT dht(PIN_DHT, DHT22);

// ===================== TODO A: ADC CONVERSION =====================
float codeToVolts(int code) {
  return (float)code * VREF / ADC_MAX;
}

float voltsToTemp(float v) {
  return (v - SENSOR_V0) / SENSOR_SLOPE;
}

// ===================== TODO B: ALARM WITH HYSTERESIS =====================
bool updateAlarm(bool alarmOn, float t) {
  if (t >= T_TH) {
    return true;
  }
  else if (t < T_TH - HYST) {
    return false;
  }
  else {
    return alarmOn;
  }
}

// ===================== TODO C: JSON PAYLOAD =====================
void buildPayload(char* out, size_t n, float t, float h) {
  char tbuf[10], hbuf[10];

  dtostrf(t, 1, 1, tbuf);
  dtostrf(h, 1, 1, hbuf);

  snprintf(out, n,
           "{\"id\":\"s%s\",\"t\":%s,\"h\":%s,\"p\":%lu}",
           STUDENT_ID4, tbuf, hbuf, T_INTERVAL_S);
}

// ===================== FIXED CODE BELOW =====================
void printTime() {
  unsigned long ms = millis();

  Serial.print('[');
  Serial.print(ms / 1000);
  Serial.print('.');

  unsigned long frac = ms % 1000;

  if (frac < 100) Serial.print('0');
  if (frac < 10) Serial.print('0');

  Serial.print(frac);
  Serial.print(" s] ");
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_GREEN, OUTPUT);

  dht.begin();

  Serial.print("CDE2243 | s");
  Serial.print(STUDENT_ID4);
  Serial.print(" | ");
  Serial.print(BOARD);
  Serial.print(" | T_th=");
  Serial.print(T_TH, 1);
  Serial.print(" h=");
  Serial.print(HYST, 1);
  Serial.print(" T=");
  Serial.print(T_INTERVAL_S);
  Serial.print("s | MODE=");

  Serial.println(
    MODE == MODE_ADC ? "ADC" :
    (MODE == MODE_PERIODIC ? "PERIODIC" : "EVENT")
  );
}

unsigned long nextSendMs = 0;
unsigned long nextReadMs = 0;
unsigned long msgCount = 0;
bool alarmOn = false;

void loop() {
  unsigned long now = millis();

#if MODE == MODE_ADC

  if (now >= nextReadMs) {
    nextReadMs = now + 250;

    int code = analogRead(PIN_POT);
    float v = codeToVolts(code);
    float t = voltsToTemp(v);

    bool alarm = (t >= T_TH);

    digitalWrite(PIN_RED, alarm ? HIGH : LOW);

    printTime();

    Serial.print("code=");
    Serial.print(code);

    Serial.print(" V=");
    Serial.print(v, 3);

    Serial.print(" T=");
    Serial.print(t, 2);

    Serial.println(alarm ? " ALARM" : "");
  }

#elif MODE == MODE_PERIODIC

  if (now >= nextSendMs) {
    nextSendMs += T_INTERVAL_S * 1000UL;

    float t = dht.readTemperature();
    float h = dht.readHumidity();

    if (isnan(t) || isnan(h)) {
      t = -99.9;
      h = -99.9;
    }

    char payload[96];

    buildPayload(payload, sizeof(payload), t, h);

    msgCount++;

    digitalWrite(PIN_GREEN, HIGH);

    printTime();

    Serial.print("msg#");
    Serial.print(msgCount);
    Serial.print(' ');
    Serial.print(payload);
    Serial.print(" len=");
    Serial.println(strlen(payload));

    delay(50);

    digitalWrite(PIN_GREEN, LOW);
  }

#elif MODE == MODE_EVENT

  if (now >= nextReadMs) {
    nextReadMs = now + 2000;

    float t = dht.readTemperature();

    if (!isnan(t)) {
      bool newState = updateAlarm(alarmOn, t);

      if (newState != alarmOn) {
        alarmOn = newState;

        msgCount++;

        digitalWrite(PIN_RED, alarmOn ? HIGH : LOW);

        printTime();

        Serial.print("EVENT#");
        Serial.print(msgCount);

        Serial.print(alarmOn ? " ALARM ON  t=" : " ALARM OFF t=");

        Serial.println(t, 1);
      }
    }
  }

#endif
}
