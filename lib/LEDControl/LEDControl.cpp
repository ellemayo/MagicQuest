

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

// Startup light sequence - magical power-on animation
void startup_light_sequence() {
  Serial.println("Starting LED startup sequence");
  
  // Turn off all LEDs first
  fill_solid(leds, NUM_LEDS, CRGB::Black);
  FastLED.show();
  delay(200);
  
  // Rainbow sweep effect
  for (int brightness = 0; brightness <= 50; brightness += 5) {
    for (int i = 0; i < NUM_LEDS; i++) {
      leds[i] = CHSV(i * 255 / NUM_LEDS, 255, brightness);
    }
    FastLED.show();
    delay(50);
  }
  
  // Fade to white and then to black
  fill_solid(leds, NUM_LEDS, CRGB::White);
  FastLED.setBrightness(20);
  FastLED.show();
  delay(500);
  
  // Fade out
  for (int brightness = 20; brightness >= 0; brightness -= 2) {
    FastLED.setBrightness(brightness);
    FastLED.show();
    delay(50);
  }
  
  // Set back to normal brightness and turn off
  FastLED.setBrightness(10);
  fill_solid(leds, NUM_LEDS, CRGB::Black);
  FastLED.show();
  
  Serial.println("LED startup sequence complete");
}

// Turn off all LEDs
void turn_off_leds() {
  fill_solid(leds, NUM_LEDS, CRGB::Black);
  FastLED.show();
}

// Fade out LEDs gradually
void fade_out_leds() {
  int current_brightness = FastLED.getBrightness();
  
  // Fade from current brightness down to 0
  for (int brightness = current_brightness; brightness >= 0; brightness -= 1) {
    FastLED.setBrightness(brightness);
    FastLED.show();
    delay(20); // 20ms per step for smooth fade
  }
  
  // Turn off LEDs and restore original brightness
  fill_solid(leds, NUM_LEDS, CRGB::Black);
  FastLED.setBrightness(10); // Restore to default brightness
  FastLED.show();
}