#include <Arduino.h>

#define ADC_PIN 4
#define VREF 3100
#define ADC_RESOLUTION 4095
#define LED_OUT 9

const u16_t SWITCHING_THRESHOLD = 2000;
const u8_t THRESHOLD_GAP = 50;

bool isLedEnabled = false;

int rawToMillivolts(int adcRawData)
{
  return ((long)adcRawData * VREF) / ADC_RESOLUTION;
}

void setup()
{
  Serial.begin(115200);
  delay(1000);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
  pinMode(LED_OUT, OUTPUT);
}

void loop()
{
  int adcRawData = analogRead(ADC_PIN);
  int calcVoltageMv = rawToMillivolts(adcRawData);
  if (calcVoltageMv < SWITCHING_THRESHOLD - THRESHOLD_GAP && isLedEnabled == false)
  {
    Serial.printf("LED ON - voltage: %d\n", calcVoltageMv);
    digitalWrite(LED_OUT, HIGH);
    isLedEnabled = true;
  }
  else if (calcVoltageMv > SWITCHING_THRESHOLD + THRESHOLD_GAP && isLedEnabled == true)
  {
    Serial.printf("LED OFF - voltage: %d\n", calcVoltageMv);
    digitalWrite(LED_OUT, LOW);
    isLedEnabled = false;
  }
}