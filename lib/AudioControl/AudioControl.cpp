
#include <AudioControl.h>
#include "sounds/AllSounds.h"

// Simple tone generation using ESP32 DAC
void setup_audio() {
  // Enable DAC channel 1 (GPIO25)
  dac_output_enable(DAC_CHANNEL_1);
  // Set to neutral/silence level immediately to prevent buzzing
  dac_output_voltage(DAC_CHANNEL_1, 128);
  Serial.println("Audio DAC initialized on GPIO25 - silence set");
}

void play_tone(int frequency, int duration) {
  const int sampleRate = 8000;
  const int samples = sampleRate * duration / 1000;
  
  for (int i = 0; i < samples; i++) {
    // Generate sine wave
    float angle = 2.0 * PI * frequency * i / sampleRate;
    int value = (int)(127 * sin(angle)) + 128; // Scale to 0-255 for DAC
    
    // Output to DAC
    dac_output_voltage(DAC_CHANNEL_1, value);
    
    // Small delay to maintain sample rate
    delayMicroseconds(1000000 / sampleRate);
  }
  
  // Silence
  dac_output_voltage(DAC_CHANNEL_1, 128);
}

void play_audio_data(const unsigned char* audio_data, unsigned int length, unsigned int sample_rate) {
  Serial.print("Playing audio data, length: ");
  Serial.print(length);
  Serial.print(", sample rate: ");
  Serial.println(sample_rate);
  
  // Calculate timing - use more precise timing for better quality
  unsigned long total_time_us = (unsigned long)length * 1000000UL / sample_rate;
  unsigned long start_time = micros();
  
  for (unsigned int i = 0; i < length; i++) {
    // Calculate when this sample should play
    unsigned long target_time = start_time + ((unsigned long)i * 1000000UL / sample_rate);
    
    // Read sample from PROGMEM if stored there, otherwise from RAM
    unsigned char sample;
    if ((uintptr_t)audio_data >= 0x40000000) {
      // Data is in flash memory (PROGMEM)
      sample = pgm_read_byte(&audio_data[i]);
    } else {
      // Data is in RAM
      sample = audio_data[i];
    }
    
    // Output to DAC
    dac_output_voltage(DAC_CHANNEL_1, sample);
    
    // Wait until it's time for the next sample
    while (micros() < target_time) {
      // Busy wait for precision - could yield() here if needed
      delayMicroseconds(1);
    }
  }
  
  // Return to silence
  dac_output_voltage(DAC_CHANNEL_1, 128);
  
  Serial.print("Audio playback completed in ");
  Serial.print((micros() - start_time) / 1000.0);
  Serial.println(" ms");
}

// Simplified audio playback using AudioData struct
void play_audio(const AudioData& audio) {
  play_audio_data(audio.data, audio.length, audio.sample_rate);
}

bool play_sound() {
  Serial.println("Playing magical sound");
  
  // Play embedded audio file using simplified interface
  play_audio(spell_sound);
  
  return true;
}

// Function to play different sounds for different wands
void play_wand_sound() {
  Serial.println("Playing wand activation sound");
  play_audio(wand_sound);
}

void play_spell_sound() {
  Serial.println("Playing spell sound");
  play_audio(spell_sound);
}

// Specific sounds for each wand
void play_august_sound() {
  Serial.println("Playing August's sound (Blue Magic)");
  play_audio(chimes);
}

void play_ophelia_sound() {
  Serial.println("Playing Ophelia's sound (Green Magic)");
  play_audio(sparkle);
}

void play_evalette_sound() {
  Serial.println("Playing Evalette's sound (Purple Magic)");
  play_audio(wand);
}

void play_startup_sound() {
  Serial.println("Playing startup sound");
  play_audio(swoosh);
}
