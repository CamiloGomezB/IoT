#include <Arduino.h>
#include <math.h>

const int PIN_DAC = 25;     // DAC1
const int PIN_ADC = 34;     // ADC1 (lee la señal que viene de 25)
const int PIN_POT = 32;     // Potenciómetro (cámbialo a 32 en el JSON)
const int PIN_BTN = 27;     // Botón a GND (INPUT_PULLUP)

bool running = true;
int lastBtn = HIGH;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BTN, INPUT_PULLUP);

  analogReadResolution(12);          // 0..4095
  analogSetAttenuation(ADC_11db);    // rango mayor
}

void loop() {
  // Toggle con botón
  int b = digitalRead(PIN_BTN);
  if (lastBtn == HIGH && b == LOW) {
    running = !running;
    delay(150);
  }
  lastBtn = b;

  // Pot controla velocidad (frecuencia)
  int pot = analogRead(PIN_POT);           // 0..4095
  float step = 0.02f + (pot / 4095.0f) * 0.25f; // 0.02..0.27 aprox

  static float phase = 0.0f;

  int dacVal = 0;
  if (running) {
    float s = (sinf(phase) + 1.0f) * 0.5f; // 0..1
    dacVal = (int)(s * 255.0f);            // 0..255
    dacWrite(PIN_DAC, dacVal);

    phase += step;
    if (phase > 2 * PI) phase -= 2 * PI;
  } else {
    dacWrite(PIN_DAC, 0);
    dacVal = 0;
  }

  int adcVal = analogRead(PIN_ADC);

  // Plotter: 2 curvas (ADC y DAC)
  Serial.print(adcVal);
  Serial.print(" ");
  Serial.println(dacVal);

  delay(10);
}