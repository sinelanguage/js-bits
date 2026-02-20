# West Coast Drum Machine (VST3)

A simple west-coast-inspired percussive synth plugin built with JUCE.

## What it does

- **VST3 instrument only** (no AU target)
- **Percussive engine** tuned for drum-machine-style triggering from MIDI notes
- **West coast flavor** via wavefolding, modulation timbre control, and low-pass-gate-style contour
- **Polished hardware-inspired UI** (inspired by premium synth interfaces, including Arturia-like panel styling cues)

## Sound architecture

Each trigger uses:

1. A folded oscillator body (with timbre modulation)
2. A short transient click + controllable noise exciter
3. A dynamic low-pass gate contour that opens with the amplitude envelope
4. Stereo spread and output drive

## Parameters

- **Decay**: overall one-shot envelope length
- **Punch**: pitch-envelope intensity for impact
- **Click**: transient attack click level
- **Noise**: noise exciter amount
- **Fold**: wavefolder intensity
- **Timbre**: modulation depth / spectral motion
- **LPG Tone**: low-pass gate base cutoff
- **Body Mix**: blend between sub/body and folded tone
- **Drive**: output saturation amount
- **Stereo**: per-hit random pan spread
- **Tune**: global semitone transposition

## Build (macOS / Windows / Linux)

Prerequisites:

- CMake 3.24+
- C++20 compiler
- Git (for JUCE FetchContent)

Build commands:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Generated VST3 output is placed under JUCE artefact directories inside `build` (path depends on generator/OS, usually under `WestCoastDrumMachine_artefacts`).

## Usage notes

- Load it as a VST3 instrument in your DAW.
- Trigger with MIDI notes (drum-rack or piano roll).
- Lower notes produce deeper drum tones, higher notes become brighter/percussive.

## Branding / style note

This project takes visual inspiration from modern premium hardware-software synth design language.  
It does **not** include any Arturia assets, logos, or proprietary artwork.
