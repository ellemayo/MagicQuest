#include <Arduino.h>

#include <IRControl.h>
#include <LEDControl.h>
#include <ServoControl.h>
#include <AudioControl.h>

// Note: WAV files removed to save flash space
// Using tone-based sounds instead (see TONE_SOUNDS_GUIDE.md)

// Cooldown management - prevent activations too close together
const unsigned long COOLDOWN_PERIOD = 5000; // 5 seconds in milliseconds
unsigned long last_activation = 0;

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
  
  // Audio Setup (sets DAC to silence immediately)
  setup_audio();
  
  // Startup sequence - lights and sound
  Serial.println("Starting magical startup sequence...");
  startup_light_sequence();
  delay(500); // Small pause between light and sound
  play_startup_sound();
  
  Serial.println("MagiQuest system ready!");
}

void loop() {
  
  // Check for IR input
  uint32_t wand_id = loop_ir();
  
  // Get current time
  unsigned long current_time = millis();
  
  // Check if enough time has passed since last activation (applies to all wands)
  if (wand_id != 0 && current_time - last_activation >= COOLDOWN_PERIOD) {
    switch (wand_id)
    {
      case WAND_AUGUST:
        Serial.println("August's wand activated!");
        set_color(CRGB::Blue);
        delay(5);  // Small delay before servo movement to prevent power spike
        play_august_sound();  // Specific sound for August's wand
        toggle_lid();
        break;
      case WAND_OPHELIA:
        Serial.println("Ophelia's wand activated!");
        set_color(CRGB::Green);
        delay(5);  // Small delay before servo movement to prevent power spike
        play_ophelia_sound();  // Specific sound for Ophelia's wand
        toggle_lid();
        break;
      case WAND_EVALETTE:
        Serial.println("Evalette's wand activated!");
        set_color(CRGB::Purple);
        delay(5);  // Small delay before servo movement to prevent power spike
        play_evalette_sound();  // Specific sound for Evalette's wand
        toggle_lid();
        break;
    }
    last_activation = current_time; // Update last activation time for any wand
  } else if (wand_id != 0) {
    Serial.println("Wand on cooldown - ignoring");
  }
  
  // Check if lid should auto-close
  check_auto_close();
  
  // wait a bit, and then back to receiving and decoding
  delay(100);
}
