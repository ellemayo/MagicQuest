#include <Arduino.h>
#include <DebugConfig.h>

#include <IRControl.h>
#include <LEDControl.h>
#include <ServoControl.h>
#include <AudioControl.h>

// Note: WAV files removed to save flash space
// Using tone-based sounds instead (see TONE_SOUNDS_GUIDE.md)

// Timing constants
const unsigned long COOLDOWN_PERIOD = 5000;        // 5 seconds cooldown between activations
const unsigned long STARTUP_LIGHT_DELAY = 500;     // Delay between startup light and sound
const unsigned long POWER_SETTLE_DELAY = 50;       // Delay after LEDs before servo to prevent brownout
const unsigned long MAIN_LOOP_DELAY = 100;         // Main loop iteration delay

// Cooldown management - prevent activations too close together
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

  DEBUG_PRINTLN("Comms enabled - beginning sensing");

  // Connect IR receiver
  setup_ir();

  // Connect LEDS
  setup_leds();
  
  // Connect Servo
  setup_servo();
  
  // Audio Setup (sets DAC to silence immediately)
  setup_audio();
  
  // Startup sequence - lights and sound
  DEBUG_PRINTLN("Starting magical startup sequence...");
  startup_light_sequence();
  delay(STARTUP_LIGHT_DELAY);
  play_startup_sound();
  
  DEBUG_PRINTLN("MagiQuest system ready!");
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
        DEBUG_PRINT("Wand activated (ID: ");
        DEBUG_PRINT(wand_id);
        DEBUG_PRINTLN(")");
        
        set_color(WAND_CONFIGS[i].led_color);
        delay(POWER_SETTLE_DELAY);
        WAND_CONFIGS[i].sound_function();
        toggle_lid();
        
        wand_found = true;
        break;
      }
    }
    
    if (!wand_found) {
      DEBUG_PRINT("Unknown wand ID: ");
      DEBUG_PRINTLN(wand_id);
    }
    
    last_activation = current_time; // Update last activation time for any wand
  } else if (wand_id != 0) {
    DEBUG_PRINTLN("Wand on cooldown - ignoring");
  }
  
  // Show cooldown visual feedback if in cooldown period
  if (current_time - last_activation < COOLDOWN_PERIOD && last_activation > 0) {
    cooldown_pulse();
  }
  
  // Check if lid should auto-close
  check_auto_close();
  
  // wait a bit, and then back to receiving and decoding
  delay(MAIN_LOOP_DELAY);
}
