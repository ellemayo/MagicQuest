#ifndef AUDIO_CONTROL_H
#define AUDIO_CONTROL_H

#include <Arduino.h>
#include <driver/dac.h>

// Structure to bundle audio data with its metadata
// All sound files now use this consistent format
struct AudioData {
  const unsigned char* data;    // Pointer to audio sample data
  unsigned int length;           // Number of samples
  unsigned int sample_rate;      // Playback rate in Hz
};

// Audio setup and playback functions
void setup_audio();
bool play_sound();

// Character-specific sound functions
void play_august_sound();      // August's wand (Blue Magic) - plays chimes
void play_ophelia_sound();     // Ophelia's wand (Green Magic) - plays sparkle
void play_evalette_sound();    // Evalette's wand (Purple Magic) - plays wand
void play_startup_sound();     // System startup - plays swoosh

// Generic playback functions
void play_wand_sound();        // Plays generic wand activation sound
void play_spell_sound();       // Plays generic spell sound
void play_tone(int frequency, int duration);  // Generate sine wave tone
void play_audio(const AudioData& audio);      // Play any AudioData struct (recommended)
void play_audio_data(const unsigned char* audio_data, unsigned int length, unsigned int sample_rate);  // Direct playback

#endif