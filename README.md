# MagiQuest ESP32 Audio System

## Current System Overview

This system uses **tone-based audio** for all sound effects. Tones are generated mathematically using the ESP32's DAC, providing clean, magical sounds that work perfectly with the LM386 amplifier without any hardware modifications.

## Audio Implementation

### Sound Effects
All sound effects are generated as sequences of pure tones:
- **Sparkle** - 9 tones, 2.0s - Rising magical effect
- **Chimes** - 14 tones, 4.0s - Bell-like sounds  
- **Wand** - 32 tones, 4.0s - Complex magical whoosh
- **Swoosh** - 10 tones, 2.0s - Quick movement sound
- **Box Opening** - 4 tones, 1.2s - Low creaking
- **Box Closing** - 5 tones, 1.2s - Descending close

### Character Mapping
- **August** (Blue wand) → Chimes
- **Ophelia** (Green wand) → Sparkle
- **Evalette** (Purple wand) → Wand

### Technical Details
- **DAC Output:** GPIO25 (ESP32 DAC Channel 1)
- **Sample Rate:** 8000 Hz for tone generation
- **Waveform:** Pure sine waves
- **Memory Usage:** ~3KB total (vs 15KB+ for WAV files)

## Converting Audio Files

To add new sounds, use the WAV-to-tone converter:

```bash
python tools/wav_to_tones.py <input.wav> <output.h> <name>
```

Example:
```bash
python tools/wav_to_tones.py assets/audio/mysound.wav lib/AudioControl/sounds/mysound_tones.h mysound
```

This will generate a header file with a `play_mysound_tones()` function.

## Hardware Setup

### Connections
- IR Receiver → GPIO14
- LED Strip → GPIO3
- Servo Motor → GPIO18
- Audio Output → GPIO25 → LM386 Amplifier → Speaker

### Power Notes
- 50ms delay between LED and servo activation prevents brown-out
- Audio DAC initialized to silence (128) to prevent startup noise

## Building and Uploading

```bash
# Build only
pio run

# Build and upload
pio run --target upload
```

Or use VS Code PlatformIO extension buttons.

## Adding New Wand Characters

1. Define wand ID in `lib/IRControl/IRControl.h`
2. Add case in `src/main.cpp` switch statement
3. Call appropriate tone function (or create new one)
4. Set LED color with `set_color(CRGB::Color)`

## Memory Constraints

ESP32 has 1.25MB flash limit. Current build uses tone-based sounds to stay well under this limit. If you need WAV file playback, see `docs/archive/` for historical documentation on hardware filtering requirements.

## File Structure

```
lib/AudioControl/
├── AudioControl.cpp          # Main audio implementation
├── AudioControl.h            # Audio interface
└── sounds/
    ├── AllSoundsTones.h      # Master header for all tones
    ├── sparkle_tones.h
    ├── chimes_tones.h
    ├── wand_tones.h
    ├── swoosh_tones.h
    ├── box_opening_tones.h
    └── box_closing_tones.h
```

## Additional Documentation

- `TONE_SOUNDS_GUIDE.md` - Detailed guide to tone-based audio system
- `READY_TO_TEST.md` - Testing and evaluation guide
- `.github/copilot-instructions.md` - AI coding agent context
- `docs/archive/` - Historical documentation (WAV playback attempts, hardware fixes, etc.)
