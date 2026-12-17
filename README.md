# BOAR + Strex

**Turn recorded sound into a living, playable resonator network.**

BOAR (Bank Of Automated Resonators) is an experimental acoustic-modeling, sound-design and audio-processing engine for REAPER. Instead of simply replaying a sample, BOAR extracts its evolving spectral structure and builds an editable resonator network that can be driven by another sound.

Strex is its integrated polyphonic string synthesizer. Use it as a standalone instrument, as an exciter for BOAR, or combine both into a hybrid instrument with sympathetic resonance and bridge feedback.

[**Download BOAR + Strex**](https://github.com/downfall318/BOAR/archive/refs/heads/candidate.zip) · [Installation](#installation) · [Quick start](#quick-start)

## Capabilities

- **Analyze:** multiresolution FFT, predictive spectral tracking, decay and pole estimation.
- **Model:** two 64-slot resonator banks with time-varying frequency, strength and damping.
- **Couple:** automatically fitted body coupling, a manual coupling matrix, sympathetic resonance and string–body feedback.
- **Perform:** eight-voice dual-string synthesis, MIDI pitch bend, expression, editable automation, A/B crossfades and flexible audio routing.

## Analysis modes

| Mode | Best suited to |
| --- | --- |
| **Hybrid** | Complex sounds combining tonal and broadband energy |
| **Modal** | Bells, percussion and naturally decaying resonances |
| **Spectral envelope** | Broad acoustic coloration |
| **Spectral motion** | Evolving textures and experimental sound design |
| **Body estimate** | Instrument coloration, calibrated moving poles and fitted coupling |

Body estimate works best with an isolated instrument recorded across several pitches. Quiet audio is normalized internally for analysis; ambiguous harmonic material falls back to a stationary spectral estimate.

## Installation

1. Download and extract the [candidate branch ZIP](https://github.com/downfall318/BOAR/archive/refs/heads/candidate.zip).
2. In REAPER, open **Options → Show REAPER resource path in explorer/finder**.
3. Copy the JSFX files into `Effects/BOAR/`, preserving their relative paths.
4. Copy the Lua scripts into `Scripts/`. Register them through **Actions → Show action list → New action → Load ReaScript**.
5. Run **BOAR + Strex Files.lua** for WAV browsing and Strex file presets. Refresh the FX browser and insert **JS: BOAR + Strex (FFT)**.

Requires a recent REAPER version supporting 256 JSFX parameters. WAV drag-and-drop works without the Lua helper. Remove obsolete duplicate installations and reimport older maps.

## Quick start

- **Resonating effect:** insert BOAR after an audio source or instrument. Click **Import WAV**, select a bank and analysis mode, then **Import and analyze**. Enable FX to BOAR and BOAR wet in Routing.
- **Playable instrument:** play MIDI into Strex. Enable MIDI play and Strex direct; enable Strex to BOAR to excite an imported body. New resonator banks start empty.
- **Input:** use ordinary external audio, the internal string or a user-supplied looping WAV. No excitation extraction or inverse filtering is performed.
- **Plucked string:** select **Plucked string** from the STREX factory preset menu for a dry, polyphonic short excitation burst and free string decay. Add an imported BOAR body for acoustic coloration.
- **Sound design:** edit Pitch, Gain and Q, audition individual modes, crossfade the banks and open Matrix to configure coupling.
- **Manual entry:** click **Manual...** beside the bank buttons. Select A/B, native resonator 1–64, source time range in seconds and Pitch (st), Gain (dB) or Q (octaves). Enter endpoints for Line or two levels, rate and phase for Square, Sine and Triangle. Square adds duty cycle; Triangle adds rise time. Independent **Time: 0–1** and **Value: 0–1** toggles convert the entered numbers between physical and normalized units. Normalized time spans the bank duration; normalized value 0.5 is neutral (pitch/gain ±24, Q ±4 octaves). Apply writes only the selected lane and interval, at the map's frame resolution.
- **Validate:** choose **Map → Listen → Source WAV** to audition the imported recording, or Map tones to hear the extracted resonances. The Matrix toolbar toggles fitted coupling.

## Companion tools

| Tool | Purpose |
| --- | --- |
| BOAR Automation | Independent A/B pitch and strength automation |
| BOAR Wave Menu | Waveform generation on selected automation envelopes |

## Development

Experimental acoustic models, not uniquely identified physical impulse responses. Numerical reference tests are available in [tests/](tests/README.md); full REAPER runtime and listening validation remain ongoing.

MIT License · [downfall318](https://github.com/downfall318)
