# ESP32 Audio Quality Improvement Guide

## Current Issues with Audio Quality

### 1. **Sample Rate Problems**
- Original files: 48kHz (too high for ESP32 DAC timing)
- ESP32 `delayMicroseconds()` isn't precise enough at high frequencies
- **Solution**: Downsample to 8kHz or 16kHz maximum

### 2. **Poor 8-bit Conversion**
- Simple bit-shifting loses audio quality
- No dithering or noise shaping
- **Solution**: Use proper audio processing with dithering

### 3. **Timing Inaccuracy**
- Fixed delays don't account for processing time
- Audio sounds choppy or has timing artifacts
- **Solution**: Use absolute timing instead of delays

### 4. **No Audio Processing**
- Direct conversion without filtering
- Aliasing and quantization noise
- **Solution**: Apply low-pass filtering and compression

## Improvements Made

### 1. **Enhanced Conversion Script** (`improved_wav_to_c_array.py`)
```bash
# Install requirements first
pip install numpy scipy

# Convert with improved quality
python tools/improved_wav_to_c_array.py assets/audio/chimes.wav lib/AudioControl/sounds/chimes_hq.h chimes_hq

# Options:
python tools/improved_wav_to_c_array.py input.wav output.h array_name --sample-rate 8000
```

**Features:**
- High-quality resampling using scipy
- Low-pass filtering to prevent aliasing
- Gentle compression to even out levels
- Dithering to reduce quantization noise
- PROGMEM storage for flash memory

### 2. **Improved Playback Code**
- Absolute timing instead of cumulative delays
- PROGMEM support for flash-stored audio
- Better timing precision
- Reduced jitter and dropouts

## Quick Audio Quality Test

Let's convert one file with the improved script:

```bash
cd "C:\Users\ellem\Documents\PlatformIO\Projects\MagiQuest"

# Convert chimes with high quality
python tools/improved_wav_to_c_array.py assets/audio/chimes.wav lib/AudioControl/sounds/chimes_hq.h chimes_hq --sample-rate 8000
```

## Recommended Settings

### For Different Audio Types:

**Short Effects (< 2 seconds)**
- Sample rate: 16kHz
- Good quality with reasonable memory usage

**Voice/Speech**
- Sample rate: 8kHz  
- Sufficient for speech intelligibility

**Long Music/Ambient**
- Sample rate: 8kHz
- Minimize memory usage

### Memory Usage Comparison:

| Sample Rate | 4 sec audio | Memory Used |
|-------------|-------------|-------------|
| 48kHz       | 192,000 samples | ~187 KB |
| 16kHz       | 64,000 samples | ~62 KB |
| 8kHz        | 32,000 samples | ~31 KB |

## Step-by-Step Quality Improvement

### Step 1: Install Dependencies
```bash
pip install numpy scipy
```

### Step 2: Convert One Audio File
```bash
python tools/improved_wav_to_c_array.py assets/audio/chimes.wav lib/AudioControl/sounds/chimes_hq.h chimes_hq --sample-rate 8000
```

### Step 3: Test the Difference
Add this to your AudioControl.cpp:
```cpp
#include "sounds/chimes_hq.h"

void test_audio_quality() {
  Serial.println("Playing original chimes...");
  play_audio(chimes);
  delay(1000);
  
  Serial.println("Playing high-quality chimes...");
  play_audio(chimes_hq);
}
```

### Step 4: Convert All Files (if quality improves)
```bash
# Convert all audio files with improved quality
python tools/improved_wav_to_c_array.py assets/audio/box_opening.wav lib/AudioControl/sounds/box_opening_hq.h box_opening_hq --sample-rate 8000
python tools/improved_wav_to_c_array.py assets/audio/sparkle.wav lib/AudioControl/sounds/sparkle_hq.h sparkle_hq --sample-rate 8000
# ... etc
```

## Alternative: External DAC Module

For even better quality, consider:
- MAX98357A I2S amplifier (~$5)
- Supports 16-bit audio at higher sample rates
- Much better than internal ESP32 DAC

## ESP32 Internal DAC Limitations

The ESP32's internal DAC has inherent limitations:
- 8-bit resolution only
- No built-in amplification
- Limited sample rate accuracy
- Single-ended output

These improvements work within these constraints but can't overcome the hardware limitations completely.

## Testing the Improvements

1. **Convert one file** with the improved script
2. **Compare audio quality** between old and new versions
3. **Check memory usage** - should be smaller with 8kHz
4. **Verify timing** - should sound smoother

The improved conversion script addresses the main software-based quality issues while working within ESP32 DAC hardware constraints.