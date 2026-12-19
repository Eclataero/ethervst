# ÉTHER 0.2 — ECLAT AERO

Windows-first JUCE VST3 synth prototype. Frutiger Aero visual direction, hybrid subtractive voice, scale-aware arpeggiator and 13 factory sound starting points.

## New in 0.2
- 13 factory sound starting points, selectable from FACTORY SOUNDS.
- Arpeggiator: Up / Down / Up-Down / Random.
- Rate choices: quarter, eighth, triplet eighth, sixteenth, triplet sixteenth, thirty-second.
- Key selector and scale selector: Minor, Major, Dorian, Phrygian, Harmonic Minor, Minor Pentatonic.
- Scale-aware arpeggio note generation. This is the intended "slightly detuned but in key" workflow: select the song key/scale for the arp, then use DETUNE and SOUL for controlled instability. Detune affects oscillator layers, not MIDI pitch.
- Gate control, 16-voice allocation, chorus and delay.
- Glossy aqua-glass Frutiger Aero-inspired interface.

## Build
Requires Windows 10/11, Visual Studio 2022 (Desktop development with C++), CMake, and JUCE 7/8.
1. Download JUCE: https://juce.com/get-juce/
2. Extract JUCE, e.g. `C:\JUCE`.
3. Open x64 Native Tools Command Prompt for VS 2022.
4. In this folder run:
   `cmake -B build -S . -DJUCE_DIR=C:/JUCE`
   `cmake --build build --config Release`
5. Find `ETHER.vst3` under `build/ETHER_artefacts/Release/VST3/` (or the JUCE copy destination), copy to `C:\Program Files\Common Files\VST3` if needed.
6. FL Studio > Options > Manage plugins > Find installed plugins.

## Use the arp
- Load ETHER as an instrument.
- Enable ARP ON.
- Play/hold a chord or MIDI notes.
- Set KEY and SCALE to match the song.
- Choose RATE and PATTERN.
- Use GATE to shorten/lengthen each note.
- DETUNE adds beating between oscillator layers; SOUL adds slow tonal movement.
- For an arpeggio to follow the song harmony, play chord notes that belong to the selected scale.

## Factory sound palette
BLUE HOUR, EMPTY CLUB, GLASS HEART, AFTERIMAGE, TROP D'ESCAPE, MINERAL WATER, NIGHT DRIVE, SOFT RAVE, GHOST SIGNAL, WET CHROME, LAST SUMMER, NO SIGNAL, plus INIT.

These are initial parameter-designed factory patches, not a professionally auditioned or mastered preset library. The source project has not been compiled or host-tested in this environment. Treat this as a development build; verify in FL Studio before relying on it in a release session. Save project backups and bounce MIDI/audio when committing ideas.

## Known prototype limitations
- The arpeggiator is a basic host-tempo-driven note sequencer, not yet a full MIDI-output arp. It generates internal synth notes while held MIDI notes are present.
- The current wavetable/granular ambitions are roadmap items; oscillator set is classic waveform-based.
- Some JUCE API/compiler adjustments may be needed depending on installed JUCE version.
- Factory presets are parameter snapshots, not separate `.fxp` files yet.
