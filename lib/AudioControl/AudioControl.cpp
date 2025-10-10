
#include <AudioControl.h>
#include "sounds/spell_sound.h"
#include "sounds/wand_sound.h"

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
  
  unsigned long delay_us = 1000000 / sample_rate;  // Microseconds per sample
  
  for (unsigned int i = 0; i < length; i++) {
    // Output sample to DAC
    dac_output_voltage(DAC_CHANNEL_1, audio_data[i]);
    
    // Wait for next sample
    delayMicroseconds(delay_us);
  }
  
  // Return to silence
  dac_output_voltage(DAC_CHANNEL_1, 128);
}

bool play_sound() {
  Serial.println("Playing magical sound");
  
  // Play embedded audio file instead of tones
  play_audio_data(spell_sound_data, spell_sound_length, spell_sound_sample_rate);
  
  return true;
}

// Function to play different sounds for different wands
void play_wand_sound() {
  Serial.println("Playing wand activation sound");
  play_audio_data(wand_sound_data, wand_sound_length, wand_sound_sample_rate);
}

void play_spell_sound() {
  Serial.println("Playing spell sound");
  play_audio_data(spell_sound_data, spell_sound_length, spell_sound_sample_rate);
}

// Specific sounds for each wand
void play_august_sound() {
  Serial.println("Playing August's sound (Blue Magic)");
  // For now using spell sound, replace with august_sound_data when you have it
  play_audio_data(spell_sound_data, spell_sound_length, spell_sound_sample_rate);
}

void play_ophelia_sound() {
  Serial.println("Playing Ophelia's sound (Green Magic)");
  // Play a different tone pattern for now
  play_tone(523, 300);  // C note
  play_tone(659, 300);  // E note
  play_tone(784, 400);  // G note
}

void play_evalette_sound() {
  Serial.println("Playing Evalette's sound (Purple Magic)");
  // Play wand sound for now
  play_audio_data(wand_sound_data, wand_sound_length, wand_sound_sample_rate);
}

// Startup sound - magical power-on sequence
void play_startup_sound() {
  Serial.println("Playing startup sequence");
  // Magical ascending chimes
  play_tone(262, 200);  // C4
  play_tone(330, 200);  // E4  
  play_tone(392, 200);  // G4
  play_tone(523, 400);  // C5 - longer final note
}