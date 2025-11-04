#ifndef AUDIO_CONTROL_DFPLAYER_H
#define AUDIO_CONTROL_DFPLAYER_H

#include <Arduino.h>
#include <DFRobotDFPlayerMini.h>

// Pin definitions for DFPlayer Mini
#define DFPLAYER_RX_PIN 16  // Connect to DFPlayer TX
#define DFPLAYER_TX_PIN 17  // Connect to DFPlayer RX

// Audio file mapping
// NOTE: DFPlayer Mini requires files to be numbered (0001.mp3, 0002.mp3, etc.)
// You cannot use arbitrary filenames like "sparkle.mp3" - this is a hardware limitation
// However, you can organize files in folders (01/, 02/, etc.) and play them by folder/file number
//
// Two options:
// Option 1: Root directory with numbered files (0001.mp3, 0002.mp3, etc.)
// Option 2: Folders with numbered files (01/001.mp3, 01/002.mp3, 02/001.mp3, etc.)
//
// Currently using Option 1 (root directory)
enum SoundFile {
  SOUND_STARTUP = 1,
  SOUND_SPARKLE = 2,
  SOUND_CHIMES = 3,
  SOUND_WAND = 4,
  SOUND_SWOOSH = 5,
  SOUND_BOX_OPENING = 6,
  SOUND_BOX_CLOSING = 7,
  SOUND_SPELL = 8
};

// Volume settings (0-30)
#define DEFAULT_VOLUME 25
#define MAX_VOLUME 30
#define MIN_VOLUME 0

// Setup and control functions
bool setup_audio_dfplayer();
void set_volume(uint8_t volume);
uint8_t get_volume();
bool is_audio_playing();
void stop_audio();

// Sound playback functions - simplified!
bool play_sound_file(uint8_t file_number);
bool play_sound_from_folder(uint8_t folder_number, uint8_t file_number);

// DFPlayer status functions
bool dfplayer_is_ready();
uint16_t get_file_count();
void print_dfplayer_detail(uint8_t type, int value);

#endif
