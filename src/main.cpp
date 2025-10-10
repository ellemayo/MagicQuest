#include <Arduino.h>

#include <IRControl.h>
#include <LEDControl.h>
#include <ServoControl.h>
#include <AudioControl.h>

void setup() {

  // Let's use comms for debug
  Serial.begin(115200);
  
  while (!Serial) {
    ;
  }

  Serial.println("Comms enabled - beginning sensing");

  // Connect IR receiver
  setup_ir();

  // Connect LEDS
  setup_leds();
  
  // Connect Servo
  setup_servo();
  
  // Audio Setup
  setup_audio();
}

void loop() {
  // Check for IR input
  uint32_t wand_id = loop_ir();
  
  switch (wand_id)
  {
    case WAND_AUGUST:
      set_color(CRGB::Blue);
      delay(50);  // Small delay before servo movement to prevent power spike
      play_august_sound();  // Specific sound for August's wand
      toggle_lid();
      break;
    case WAND_OPHELIA:
      set_color(CRGB::Green);
      delay(50);  // Small delay before servo movement to prevent power spike
      play_ophelia_sound();  // Specific sound for Ophelia's wand
      toggle_lid();
      break;
    case WAND_EVALETTE:
      set_color(CRGB::Purple);
      delay(50);  // Small delay before servo movement to prevent power spike
      play_evalette_sound();  // Specific sound for Evalette's wand
      toggle_lid();
      break;
  }
  
  // wait a bit, and then back to receiving and decoding
  delay(100);
}
