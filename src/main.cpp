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

// Wand configuration structure
struct WandConfig {
  uint32_t wand_id;
  CRGB led_color;
  void (*sound_function)();
};

// Centralized wand configurations
const WandConfig WAND_CONFIGS[] = {
  { WAND_1, CRGB::Blue,   play_chimes_tones  },
  { WAND_2, CRGB::Green,  play_sparkle_tones },
  { WAND_3, CRGB::Purple, play_wand_tones    }
};

const int NUM_WANDS = sizeof(WAND_CONFIGS) / sizeof(WAND_CONFIGS[0]);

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
    // Search for matching wand configuration
    bool wand_found = false;
    for (int i = 0; i < NUM_WANDS; i++) {
      if (wand_id == WAND_CONFIGS[i].wand_id) {
        Serial.print("Wand activated (ID: ");
        Serial.print(wand_id);
        Serial.println(")");
        
        set_color(WAND_CONFIGS[i].led_color);
        delay(5);  // Small delay before servo movement to prevent power spike
        WAND_CONFIGS[i].sound_function();
        toggle_lid();
        
        wand_found = true;
        break;
      }
    }
    
    if (!wand_found) {
      Serial.print("Unknown wand ID: ");
      Serial.println(wand_id);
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
