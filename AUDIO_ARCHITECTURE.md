# Audio System Architecture

## Current Structure (After Refactoring)

```
AudioControl System
│
├── AudioControl.h
│   └── Defines AudioData struct
│       └── { data*, length, sample_rate }
│
├── sounds/
│   ├── AllSounds.h (Central Hub) ⭐
│   │   ├── #include "box_opening.h"
│   │   ├── #include "box_closing.h"
│   │   ├── #include "chimes.h"
│   │   ├── #include "sparkle.h"
│   │   ├── #include "swoosh.h"
│   │   ├── #include "wand.h"
│   │   ├── #include "wand_sound.h"
│   │   └── #include "spell_sound.h"
│   │
│   ├── Individual Sound Files (All follow same pattern):
│   │   ├── box_opening.h
│   │   │   ├── const unsigned char box_opening_data[]
│   │   │   ├── const unsigned int box_opening_length
│   │   │   ├── const unsigned int box_opening_sample_rate
│   │   │   └── const AudioData box_opening ✓
│   │   │
│   │   ├── chimes.h (same pattern)
│   │   ├── sparkle.h (same pattern)
│   │   ├── swoosh.h (same pattern)
│   │   └── ... (all others follow same pattern)
│   │
│   └── SoundData.h (legacy - can be removed)
│
└── AudioControl.cpp
    ├── #include "sounds/AllSounds.h"
    ├── play_audio(const AudioData& audio) ⭐
    │   └── Unified playback interface
    │
    └── Character Functions:
        ├── play_august_sound() → chimes
        ├── play_ophelia_sound() → sparkle
        ├── play_evalette_sound() → wand
        └── play_startup_sound() → swoosh
```

## Key Improvements

### 1. Single Point of Inclusion
```cpp
// Before: Had to include individual files
#include "sounds/spell_sound.h"
#include "sounds/wand_sound.h"
// ... more includes

// After: One include for everything
#include "sounds/AllSounds.h"
```

### 2. Consistent Interface
```cpp
// All sounds use the same simple call:
play_audio(chimes);      // ✓ Clean
play_audio(sparkle);     // ✓ Clean
play_audio(box_opening); // ✓ Clean

// Instead of mixed approaches:
play_audio_data(chimes_data, chimes_length, chimes_sample_rate); // ✗ Verbose
play_tone(523, 300); // ✗ Different API
```

### 3. Structured Data
```cpp
// Each sound is a complete, self-contained package:
const AudioData chimes = {
  chimes_data,        // Raw audio samples
  chimes_length,      // How many samples
  chimes_sample_rate  // Playback speed
};

// Easy to inspect, debug, and use
Serial.println(chimes.sample_rate);  // 48000
Serial.println(chimes.length);       // 192000
```

## Sound Mapping

### Character Sounds (main.cpp)
```
August (Blue Magic)    → play_august_sound()    → chimes   (192k samples, 4 sec)
Ophelia (Green Magic)  → play_ophelia_sound()   → sparkle  (96k samples, 2 sec)
Evalette (Purple Magic)→ play_evalette_sound()  → wand     (192k samples, 4 sec)
```

### System Sounds
```
Startup Sequence       → play_startup_sound()   → swoosh   (96k samples, 2 sec)
Generic Wand           → play_wand_sound()      → wand_sound (3.2k samples, 0.4 sec)
Generic Spell          → play_spell_sound()     → spell_sound (4k samples, 0.5 sec)
```

### Available But Unused
```
box_opening            → 57.6k samples @ 48kHz (1.2 seconds)
box_closing            → 57.6k samples @ 48kHz (1.2 seconds)
```

## Adding New Sounds

### Step-by-Step Process
1. **Convert Audio**
   ```bash
   python tools/wav_to_c_array.py assets/audio/newsound.wav lib/AudioControl/sounds/newsound.h newsound
   ```

2. **Add AudioData struct** (at end of generated header)
   ```cpp
   const AudioData newsound = {
     newsound_data,
     newsound_length,
     newsound_sample_rate
   };
   ```

3. **Include in AllSounds.h**
   ```cpp
   #include "newsound.h"
   ```

4. **Use anywhere**
   ```cpp
   play_audio(newsound);
   ```

## Memory Footprint

All audio data is stored in flash memory (PROGMEM), not RAM:

| Sound        | Samples  | Duration | Size    |
|--------------|----------|----------|---------|
| chimes       | 192,000  | 4.0 sec  | ~187 KB |
| wand         | 192,000  | 4.0 sec  | ~187 KB |
| sparkle      | 96,000   | 2.0 sec  | ~94 KB  |
| swoosh       | 96,000   | 2.0 sec  | ~94 KB  |
| box_opening  | 57,600   | 1.2 sec  | ~56 KB  |
| box_closing  | 57,600   | 1.2 sec  | ~56 KB  |
| wand_sound   | 3,200    | 0.4 sec  | ~3 KB   |
| spell_sound  | 4,000    | 0.5 sec  | ~4 KB   |
| **TOTAL**    |          |          | **~681 KB** |

ESP32 has 4MB flash, so plenty of room for more sounds!
