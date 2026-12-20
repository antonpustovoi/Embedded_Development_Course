#include <Arduino.h>
#include <etl/vector.h>

struct LedConfig
{
  uint8_t pin;
  uint32_t toggleIntervalMs;
};

constexpr LedConfig LED_CONFIGS[] = {
    {LED_BUILTIN, 250},
    {8, 500},
    {15, 1000}};

constexpr size_t LED_COUNT = sizeof(LED_CONFIGS) / sizeof(LED_CONFIGS[0]);

enum class LedState
{
  OFF,
  ON
};

class Led
{
private:
  const uint8_t pin_;
  const uint32_t toggleIntervalMs_;
  uint32_t lastToggleTime_{0};
  LedState state_{LedState::OFF};

public:
  Led(uint8_t pin, uint32_t toggleIntervalMs) : pin_(pin), toggleIntervalMs_(toggleIntervalMs) {}

  void init()
  {
    pinMode(pin_, OUTPUT);
    setState(LedState::OFF);
  }

  void setState(LedState state)
  {
    state_ = state;
    digitalWrite(pin_, (state_ == LedState::ON) ? HIGH : LOW);
  }

  LedState getState() const
  {
    return state_;
  }

  void update(uint32_t currentTime)
  {
    if (currentTime - lastToggleTime_ >= toggleIntervalMs_)
    {
      const LedState nextState = (state_ == LedState::OFF) ? LedState::ON : LedState::OFF;
      setState(nextState);
      lastToggleTime_ = currentTime;
      if (nextState == LedState::ON)
      {
        Serial.printf("LED on pin %d turned ON\n", pin_);
      }
      else
      {
        Serial.printf("LED on pin %d turned OFF\n", pin_);
      }
    }
  }
};

etl::vector<Led, LED_COUNT> leds;

void setup()
{
  for (const auto &config : LED_CONFIGS)
  {
    leds.emplace_back(config.pin, config.toggleIntervalMs);
    leds.back().init();
  }
}

void loop()
{
  uint32_t currentTime = millis();
  for (auto &led : leds)
  {
    led.update(currentTime);
  }
}