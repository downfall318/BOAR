# BOAR · Bank Of Automated Resonators

**0.4.0 preview for REAPER** · One JSFX effect. Feed it a synth, then move through a recording's spectral peaks at any speed. Hold one moment and change the chord underneath it. The recording supplies control data only.

## First sound

1. Download [BOAR.jsfx](BOAR.jsfx) using GitHub's **Download raw file** button.
2. In REAPER choose **Options → Show REAPER resource path in explorer/finder**. Copy the file into **Effects**. Create **Data/BOAR** under the same resource root for WAVs. Restart REAPER or refresh the FX browser.
3. Put BOAR **after** a stereo synth. Start with the synth level low and hold a bright saw chord. The included eight-second demo map moves at 0.08×. For a stand-alone check, start playback and raise Noise exciter from off to −36 dB.
4. Try **Manual position** and sweep Position. Switch to **Free ping-pong**, Rate 0.04, Sharpness 140, Time dispersion 18%, Drift 6 cents. Try **Hold** while changing synth notes. Hold stops traversal while the filters continue receiving audio. Set Drift to zero for fixed frequencies.
5. Keep Wet at 100% to hear the bank alone. A sine wave may miss most of the modes. Add a little noise or brighten the synth. Narrow resonances can get loud when a harmonic lines up. Wet soft clipping starts enabled and applies only to the wet signal.

## Analyze a recording

Copy a mono or stereo WAV into **Data/BOAR** before loading the FX. Reopen the instance if the file list needs refreshing. Select **Source WAV**, then **Action → Analyze selected WAV**. Let REAPER process audio until the display reads Sample. The action returns to Idle automatically. File reading is synchronous, so import between takes. Analysis advances one frame per audio block.

Successful import replaces the previous map and resets mode edits. Save a preset first to keep them. The project stores the analyzed map, mode controls, drawn curves and sequence. **Restore demo** replaces the map. **Clear ringing** clears filter memory.

BOAR analyzes the first 20.48 seconds, capped at seven million interleaved samples. It averages stereo channels, so out-of-phase material can cancel. Use 44.1 or 48 kHz for best bass resolution. A 4096-point Hann FFT every 20 ms finds up to 16 peaks and matches nearby frequencies between frames. Tracks can swap at crossings or be reused after a peak disappears. Q is a synthesis setting. The analyzer does not estimate physical damping.

## Edit the sound

- **Map** shows original frequency tracks on a log scale. Click a line or one of the 16 numbered slots. The orange line follows the selected slot.
- Drag the five horizontal controls for level, rate multiplier, cycle offset, Q multiplier and transposition. Right-click a control for its default. Try Rate × −1 for contrary motion or 0 for a fixed slot. The global Modes setting enables the first N slots.
- **Pitch**, **Gain** and **Q** let you draw per-slot offsets across sample time. Center is neutral. Pitch spans ±24 semitones, gain ±24 dB, Q ±4 octaves. Blue shows the source level. Right-click the graph to clear that curve. Reset clears all edits for the selected slot.
- **Relative** normalizes the active weight vector before individual gain edits. **Absolute** retains the source envelope relative to the loudest peak. **Uniform** equalizes present peaks. Contrast exaggerates differences above 1. Spread expands frequency spacing around 440 Hz.
- **Leave ringing tails** lets the previous filter decay on frequency jumps above roughly 1.7 semitones. Each slot keeps one outgoing voice. A later jump can replace it. Glide smooths the active frequency and Q.

## Arrange movement

Position is relative to the loop region. Keep Loop end above Loop start. Manual position reads the slider directly plus mode offsets. Free modes restart with playback. Project loop derives phase from project seconds, anchor and current rate. Changing rate in this mode can jump position. Use free modes for continuous rate changes.

For repeatable movements, click **Sequence**, draw a position curve and enable **Project sequence**. The bottom is loop start and the top wraps to loop start. The 257-point curve repeats every Sequence length seconds relative to Project anchor, including before the anchor. It overrides transport and global rate. Set Position to zero for direct mapping. Right-click to restore a ramp. Per-mode rate scales this phase. Use REAPER envelopes for global controls. Seeking restores project phase, while filter history and drift depend on previous audio processing.

## Verification

Tested with the ysfx host at 48 kHz. Native REAPER window layout, mouse handling, preset recall and real-time performance still need in-host validation. The editor is designed for at least 680 pixels of width. Resize the FX window to expose the graph below the sliders.

To run the smoke tests in a fresh checkout with a built ysfx static library, set YSFX to its source directory. Use a disposable working directory because the fixture generator writes Data/BOAR/test.wav.

```sh
g++ -I"$YSFX/include" tests/smoke.cpp "$YSFX/build/libysfx.a" -lpthread -o smoke
python3 tests/fixture.py && ./smoke
python3 tests/fixture.py sweep && ./smoke sweep
```

The fixtures cover a 48 kHz mono tone and a 44.1 kHz stereo sweep. Checks include movement, hold, project sync, the default sequence, analysis, state recall, dry routing and finite output.
