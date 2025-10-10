# Audio File Guide for MagiQuest Project

## Current Setup

Your project now supports playing specific audio files for each wand! Here's how it works:

### Audio Output
- **Pin:** GPIO25 (ESP32 DAC output)
- **Hardware:** Connect a small speaker or buzzer between GPIO25 and GND
- **Optional:** Add a 100Ω resistor in series for volume control

### Current Sound Functions

1. **`play_august_sound()`** - Blue wand (August)
2. **`play_ophelia_sound()`** - Green wand (Ophelia) 
3. **`play_evalette_sound()`** - Purple wand (Evalette)

## How to Add Your Own Audio Files

### Step 1: Prepare Audio Files
1. **Format Requirements:**
   - WAV format
   - 8-bit, mono
   - 8kHz-22kHz sample rate
   - Keep under 5 seconds (memory limitations)

2. **Using Audacity (Free):**
   - Open your audio file
   - `Tracks → Stereo to Mono`
   - `Tracks → Resample` → choose 8000 Hz
   - `File → Export → Export as WAV`
   - Choose: PCM signed 8-bit

### Step 2: Convert to C Arrays
```bash
cd tools
python wav_to_c_array.py your_audio.wav your_audio.h your_audio_name

# Examples:
python wav_to_c_array.py august_spell.wav august_spell.h august_spell
python wav_to_c_array.py ophelia_magic.wav ophelia_magic.h ophelia_magic
python wav_to_c_array.py evalette_sound.wav evalette_sound.h evalette_sound
```

### Step 3: Add Header Files
1. Copy generated `.h` files to `lib/AudioControl/`
2. Include them in `AudioControl.cpp`:
   ```cpp
   #include "august_spell.h"
   #include "ophelia_magic.h" 
   #include "evalette_sound.h"
   ```

### Step 4: Update Sound Functions
Replace the placeholder sounds in `AudioControl.cpp`:

```cpp
void play_august_sound() {
  Serial.println("Playing August's sound (Blue Magic)");
  play_audio_data(august_spell_data, august_spell_length, august_spell_sample_rate);
}

void play_ophelia_sound() {
  Serial.println("Playing Ophelia's sound (Green Magic)");
  play_audio_data(ophelia_magic_data, ophelia_magic_length, ophelia_magic_sample_rate);
}

void play_evalette_sound() {
  Serial.println("Playing Evalette's sound (Purple Magic)");
  play_audio_data(evalette_sound_data, evalette_sound_length, evalette_sound_sample_rate);
}
```

## Audio File Size Guidelines

- **2 seconds @ 8kHz:** ~16KB
- **5 seconds @ 8kHz:** ~40KB  
- **Total ESP32 Flash:** 4MB (plenty of space)
- **RAM usage:** Audio plays directly from flash, minimal RAM impact

## Example Audio Ideas

### Magic Spell Sounds
- Mystical chimes
- Magical "whoosh" effects
- Enchanted bell sounds
- Ethereal tones

### Character-Specific Sounds
- **August (Blue):** Water/ice magic sounds
- **Ophelia (Green):** Nature/earth magic sounds  
- **Evalette (Purple):** Lightning/energy magic sounds

## Testing Your Audio

1. Upload the firmware
2. Use Serial Monitor to see debug messages
3. Point MagiQuest wand at IR receiver
4. Listen for the specific sound for each wand

## Troubleshooting

### No Sound
- Check GPIO25 connection
- Verify speaker/buzzer polarity
- Check Serial Monitor for debug messages

### Distorted Sound
- Add a 100Ω resistor in series
- Try lower volume audio files
- Check sample rate (8kHz recommended)

### Memory Issues
- Keep audio files under 5 seconds
- Use 8-bit instead of 16-bit audio
- Lower sample rate if needed

## Alternative: SD Card Audio (Future Enhancement)

For longer audio files, consider:
1. SD card module
2. ESP32-audioI2S library with file playback
3. Store audio files on SD card instead of flash memory