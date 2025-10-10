

#include <LEDControl.h>

CRGB leds[NUM_LEDS];

void setup_leds() {
  // Register LEDS
  //FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);  // GRB ordering is assumed
  FastLED.addLeds<WS2812B, DATA_PIN, GRB>(leds, NUM_LEDS);  // GRB ordering is typical
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 200);  // Reduced from 400mA to 200mA
  FastLED.setBrightness(10);  // Reduced from 20 to 10 (50% dimmer)

  fill_solid(leds, NUM_LEDS, CRGB::Black);
  FastLED.show();
}

bool set_color(CRGB color) {
  fill_solid(leds, NUM_LEDS, color);
  FastLED.show();

  return true;
}