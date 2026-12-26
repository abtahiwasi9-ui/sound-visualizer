// Sound-Reactive LED Visualizer
// ESP32 + MAX4466 microphone + 3 chained WS2812 LEDs
// Library: FastLED
//
// Wiring:
//   LED 1 DI -> GPIO13, LED 1 DO -> LED 2 DI, LED 2 DO -> LED 3 DI
//   Mic OUT  -> GPIO39 (labeled VN on the board)
//   LED 5V -> VIN, mic VCC -> 3V3, all GNDs connected together

#include <FastLED.h>

const int DATA_PIN = 13;
const int NUM_LEDS = 3;
const int MIC_PIN = 39;

CRGB leds[NUM_LEDS];

float runningAverage = 1890;

void setup() {
  FastLED.addLeds<WS2812, DATA_PIN, GRB>(leds, NUM_LEDS);
  Serial.begin(115200);
}

void loop() {
  int level = analogRead(MIC_PIN);

  // update the slow-moving average
  runningAverage = runningAverage * 0.95 + level * 0.05;

  // how far above average is the current reading?
  float spikeAmount = level - runningAverage;

  Serial.print(level);
  Serial.print(" ");
  Serial.println(runningAverage);

  // reset all LEDs first
  leds[0] = CRGB::Black;
  leds[1] = CRGB::Black;
  leds[2] = CRGB::Black;

  if (spikeAmount >= 300) {
    leds[2] = CRGB::Blue;
  } else if (spikeAmount >= 200) {
    leds[1] = CRGB::Orange;
  } else if (spikeAmount >= 100) {
    leds[0] = CRGB::Pink;
  }

  FastLED.show();
  delay(5);
}
