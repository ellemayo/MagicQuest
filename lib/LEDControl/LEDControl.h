#ifndef LED_CONTROL_H
#define LED_CONTROL_H

#include <FastLED.h>

// How many leds in your strip?
#define NUM_LEDS 24
#define DATA_PIN 3

// Define the array of leds
extern CRGB leds[NUM_LEDS];

void setup_leds();
bool set_color(CRGB color);
void startup_light_sequence();
void turn_off_leds(); // Turn off all LEDs
void fade_out_leds(); // Fade out LEDs gradually

#endif