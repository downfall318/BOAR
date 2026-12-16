# BOAR + Strex

**Turn recorded sound into a living, playable resonator network.**

BOAR (Bank Of Automated Resonators) is an experimental acoustic-modeling, sound-design and audio-processing engine for REAPER. Instead of simply replaying a sample, BOAR extracts its evolving spectral structure and builds an editable resonator network that can be driven by another sound.

Strex is its integrated polyphonic string synthesizer. Use it as a standalone instrument, as an exciter for BOAR, or combine both into a hybrid instrument with sympathetic resonance and bridge feedback.

[**Download BOAR + Strex**](https://github.com/downfall318/BOAR/archive/refs/heads/main.zip) · [Installation](#installation) · [Quick start](#quick-start)

## Capabilities

- **Analyze:** multiresolution FFT, predictive spectral tracking, decay and pole estimation.
- **Model:** two 64-slot resonator banks with time-varying frequency, strength and damping.
- **Couple:** automatically fitted body coupling, a manual coupling matrix, sympathetic resonance and string–body feedback.
- **Reconstruct:** regularized excitation estimation, independent time-domain resynthesis and audible reconstruction-error diagnostics.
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

1. Download and extract the [main branch ZIP](https://github.com/downfall318/BOAR/archive/refs/heads/main.zip).
2. In REAPER, open **Options → Show REAPER resource path in explorer/finder**.
3. Copy the JSFX files and the `shared` directory into `Effects/BOAR/`, preserving their relative paths.
4. Copy the Lua scripts into `Scripts/`. Register them through **Actions → Show action list → New action → Load ReaScript**.
5. Run **BOAR + Strex Files.lua** for WAV browsing and Pads file presets. Refresh the FX browser and insert **JS: BOAR + Strex (FFT)**.

Requires a recent REAPER version supporting 256 JSFX parameters. WAV drag-and-drop works without the Lua helper. Remove obsolete duplicate installations and reimport older maps.

## Quick start

- **Resonating effect:** insert BOAR after an audio source or instrument. Click **Import WAV**, select a bank and analysis mode, then **Import and analyze**. Enable FX to BOAR and BOAR wet in Routing.
- **Playable instrument:** play MIDI into Strex. Enable MIDI play and Strex direct; enable Strex to BOAR to excite an imported body. New resonator banks start empty.
- **Sound design:** edit Pitch, Gain and Q, audition individual modes, crossfade the banks and open Matrix to configure coupling.
- **Manual entry:** click **Manual...** beside the bank buttons. Select A/B, native resonator 1–64, source time range in seconds and Pitch (st), Gain (dB) or Q (octaves). Enter endpoints for Line or two levels, rate and phase for Square, Sine and Triangle. Square adds duty cycle; Triangle adds rise time. Independent **Time: 0–1** and **Value: 0–1** toggles convert the entered numbers between physical and normalized units. Normalized time spans the bank duration; normalized value 0.5 is neutral (pitch/gain ±24, Q ±4 octaves). Apply writes only the selected lane and interval, at the map's frame resolution.
- **Validate:** import with Body estimate and choose **Map → Listen** to compare Source WAV, Excitation estimate, Reconstructed WAV and Reconstruction error. The Matrix toolbar toggles fitted coupling.
- **Export excitation:** after Body estimate analysis, select Edit A or Edit B and open **Map → Save raw WAV**. Run the updated `BOAR + Strex Files.lua` helper for the file dialog. Exports the raw inverse estimate as stereo 32-bit float WAV at the original sample rate, without audition gain or fades. The diagnostic buffer is limited to 262,144 frames and is not saved in project state; reanalyze after reopening a project. **Save neutral WAV** renders a new broadband stereo excitation from the same selected bank, at its original rate and approximate local RMS. It does not change the captured Strex source or its fit.
- **Sample-driven Strex:** open the Pads **Excite** page. Choose Procedural, Bank A/B (after Body estimate), or Load WAV. Selecting a bank captures its excitation; click again after reanalysis to refresh. Every note injects its own stereo playhead into the two tuned string delay loops. Blend, drive gain, rate (0.25–4×), fixed/pitch-relative playback (C4 reference), One-shot, Sustain (loop while held), and Loop are independent controls. The excitation snapshot and settings save with the REAPER project, not the Pads preset. Bank capture and WAV loading retain at most 262,144 frames; the internal drive uses bounded RMS-aware scaling, DC blocking and a 0–4× drive gain range. For short attacks reduce Amp A and try One-shot; for pads try Sustain and a moderate blend. Enable Strex to BOAR and adjust the Matrix's bridge return and fitted coupling to hear the analyzed body.
- **Remodeled excitation:** in **Excite**, choose **Remodeled** from the **Model** dropdown. A bounded FFT pass extracts eight-band stereo energy, dominant partial frequency/amplitude and stereo phase offsets, with approximately 10 ms control frames (longer at low source sample rates). Strex generates fresh band-shaped noise and continuous-phase partials per voice and injects them into its string loops, rather than playing the recorded waveform. Original audio remains active while the Remodeled model is building. The excitation model is rebuilt from the saved snapshot on project recall. It is a statistical spectral model, not a physical identification of the original excitation mechanism; noisy stereo coherence and multiple partials in a single band are approximate.
- **Pitch-neutral excitation:** the **Model** dropdown also offers **Neutral** (all band energy resynthesized as broadband texture), **MIDI cycle** (up to six estimated harmonic amplitudes and relative phases regenerated at the played MIDI note, including pitch bend), and **Hybrid** (MIDI cycle plus residual broadband texture). These three modes do not replay original samples or advance the envelope at the MIDI pitch ratio; Rate controls envelope timing independently. Original and Remodeled retain their existing source-pitched behavior. Neutral and Hybrid preserve broad coloration and approximate local RMS, not the original waveform or exact stereo noise coherence. Harmonic tracking is approximate for polyphonic/ambiguous sources; MIDI cycle may be silent on unpitched material.
- **Clean voice:** captured excitation defaults to **Voice: Clean**, independent of the Pads preset. It uses two matched stereo string loops at the same pitch, short attack/release controls, independent level, damping and bend range, no preset detuning/drift, no pad space or sympathetic coupling, and no preset-based BOAR Q scaling or manual matrix links. Fitted BOAR coupling remains available. The Amp/Strings pages expose the clean voice settings; choose **Voice: Pads** to restore the existing preset sound. Fit string/body again for the selected voice profile; fits from another profile are bypassed. Clean settings save in project state, not Pads presets.
- **Fit string / body:** capture the matching Bank A/B Body estimate excitation, then open **Excite → Fit string / body... → Fit from bank**. Prefer a steady single-note recording. Auto F0 uses a narrow, reliable detected pitch range; otherwise set the reference MIDI note (default C4). The bounded spectral optimizer compares the original WAV against the independently reconstructed BOAR body, using the excitation-to-body cross-spectrum to approximate bridge feedback. It jointly estimates loop T60, frequency-dependent loss, first-order allpass dispersion, tuning offset (±40 cents) and bridge return (0–8%). Fitted ON/OFF switches without overwriting manual controls. It accepts only improved level-independent spectral RMS, and saves the accepted parameters with the excitation snapshot. Recapture invalidates the fit; after reopening, reanalyze and recapture before refitting. This is a small-signal, frozen spectral surrogate, not a full time-domain fit or unique recovery of physical parameters. Actual audible results depend on MIDI, envelopes, routing, bank motion, output mix and bridge nonlinearity.

## Companion tools

| Tool | Purpose |
| --- | --- |
| BOAR Automation | Independent A/B pitch and strength automation |
| BOAR Excitation Extractor | Upstream excitation/residual processing |
| BOAR Link | Extractor pairing |
| BOAR Wave Menu | Waveform generation on selected automation envelopes |

## Development

Experimental acoustic models, not uniquely identified physical impulse responses. Numerical reference tests are available in [tests/](tests/README.md); full REAPER runtime and listening validation remain ongoing.

MIT License · [downfall318](https://github.com/downfall318)
