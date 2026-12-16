# BOAR + Strex · candidate

**Bank Of Automated Resonators + polyphonic Strex instrument for REAPER.** This branch consolidates BOAR and the latest Strex Pads implementation into a single primary effect, supporting MIDI instruments, audio processing, and hybrid setups. Both 64-slot resonator banks process the same excitation independently. Strex provides eight polyphonic dual-string voices, drive and amplitude envelopes, pad diffusion, sympathetic resonance and bridge feedback.

[Download FFT branch ZIP](https://github.com/downfall318/BOAR/archive/refs/heads/fft.zip) · [Install](#installation) · [Routing](#routing) · [Import a WAV](#import-a-wav) · [Automation](#automation-setup) · [Live pairing](#live-pairing)

## Installation

Use a recent REAPER release supporting 256 JSFX parameters. Download the candidate ZIP, extract it and open **Options → Show REAPER resource path in explorer/finder**.

Copy the files to the following locations relative to that resource path:

| Path | Purpose |
| --- | --- |
| `Effects/BOAR/BOAR + Strex.jsfx` | **Primary effect**, both instrument and resonator bank |
| `Effects/BOAR/shared/excitation.jsfx-inc` | Required shared excitation DSP |
| `Effects/BOAR/BOAR Automation.jsfx` | Optional independent A/B pitch and strength envelopes |
| `Effects/BOAR/BOAR Excitation Extractor.jsfx` | Optional upstream excitation/residual processing |
| `Scripts/BOAR + Strex Files.lua` | File dialogs for WAV browsing and Pads preset load/save |
| `Scripts/BOAR Link.lua` | Optional extractor pairing |
| `Scripts/BOAR Wave Menu.lua` | Optional waveform additions to selected automation points |

Keep the shared directory next to the JSFX files. Refresh the FX browser (or restart REAPER), search for **BOAR + Strex** and insert **JS: BOAR + Strex (FFT)**. Register each desired Lua script under **Actions → Show action list → New action → Load ReaScript**. Run **BOAR + Strex Files.lua** once and keep it running for file dialogs; no extension is required. Without the helper, WAV drag-and-drop and ordinary plugin processing still work.

### FX order

| Setup | Track FX chain |
| --- | --- |
| Combined MIDI instrument | BOAR + Strex |
| External audio effect | Audio item or instrument → BOAR + Strex |
| Independent per-bank automation | BOAR Automation → BOAR + Strex |
| Linked extraction | BOAR Excitation Extractor → BOAR + Strex |
| Both companions | BOAR Excitation Extractor → BOAR Automation → BOAR + Strex |

The track's audio or upstream instrument supplies external excitation. Place Automation directly before the combined plugin; its private SysEx messages are consumed internally even when MIDI play or ordinary MIDI thru is disabled. **BOAR Link** inserts/pairs the extractor with the combined effect.

### Migration

The old `BOAR.jsfx` is removed on this branch; the original main branch and its history are unchanged. Because the filename and FX description change, REAPER projects referencing the old filename will not automatically locate the new effect. Keep your old installation for older projects, back up existing maps/presets, and use the new effect in a new instance or migrate on a copy. The combined effect retains established parameter indices and communication protocols; automatic migration of every old FX state has not been verified. Do not delete your working legacy installation until you have checked existing projects.

## First sound

New banks are empty. For a MIDI instrument, enable MIDI play and Strex direct under **Routing**, play a held chord, and adjust Dry. To hear a resonating body, create a manual A bank under Tuning or import a WAV; enable Strex to BOAR and BOAR wet and adjust Wet. For external audio processing, use the audio-effect routing configuration below. MUTE ALL silences both paths and clears active voices; RESUME restores processing. The factory map demos have been removed.

## Try a resonator with MIDI

In BOAR + Strex, open **Audition**, select a tile and click **Try**. Play a MIDI item or monitor a MIDI keyboard. Use **All channels** if the footer reports a filtered note. BOAR MIDI modulation can stay off.

- **MIDI** follows the most recent held note and pitch wheel. This is the default for an empty A bank. It gives the selected slot a temporary active resonance even without a map. The actual instrument excites it. MIDI pitch replaces the source tuning and source automation for this preview, with 18 dB of headroom. Pitch, Strength and Q still adjust the shared pair. Pads plays the whole chord through one preview resonance. The final note pitch is retained for the release tail.
- **Map** keeps the original frequency, activity and source automation. This is the default with a loaded bank. If the selected slot has no active mode, switch to MIDI or choose another tile.
- **In mix** switches from solo to the wet resonator ensemble without leaving Try. The normal A/B crossfade, slot mutes and mode count apply. Move the crossfade toward the edited bank if you cannot hear it. **Solo** isolates the selected resonator again. Audition keeps the dry signal off.
- **Stop** ends Try and clears the solo. Close Audition for the normal mix. Try leaves the map unchanged until you explicitly copy a value. Copy never writes REAPER envelopes. Use Map to check the sound of shared envelope values in context.

### Copy a flat line

Click **Copy flat** beside a Point field to replace that lane across the selected resonator's entire timeline. **Copy all** replaces Pitch, Gain and Q together. Its label identifies the destination, including remapped B slots. The editor exits Try and opens the copied lane (Pitch for all three). Save your project first if you need the existing curves.

The flat lines store pitch offset in semitones, Strength as gain in dB and Q as a log2 multiplier. A Point of 0.75 means +12 semitones, +12 dB or double Q. Existing map frequencies, levels and REAPER automation remain in effect, including any absolute pitch overrides. A flat pitch offset still follows the source pitch. For an empty slot, Copy uses the latest bent MIDI note or 440 Hz as its base. Preview headroom is excluded.

Pitch Point accepts normalized 0–1 values, note names such as C#4 or Bb3 (C4 = MIDI 60), and frequencies such as 440 Hz or 440. An active map pitch or held/recent MIDI pitch supplies the reference. The target is converted to the existing ±24-semitone offset at the current preview pitch; values outside that range are rejected rather than clipped. If the map or MIDI note later changes, the offset follows it. Use Tuning → Absolute for a permanently fixed frequency. Strength and Q still accept normalized values only.

Clicking Copy also accepts a valid typed Point without requiring Enter. The editor reports the saved slot and values below the graph. Drawing or right-clicking a lane replaces its saved flat line. When you reopen Try, it reads the flat values from that bank and slot. The preview substitutes those values once. Copy creates a REAPER undo point. Save the project to retain edits across sessions. A newly copied pitch line also offsets an Absolute tuning target. Absolute Hz or MIDI automation from the companion can still override this target.

In **BOAR + Strex**, the themed upper controls sit above the resonator editor, not on a separate screen. Open **Controls** next to MUTE ALL to select a page. At the default 820 × 920 graphical size, each parameter occupies one horizontal row; shorter windows use two columns when there is enough space, or hide the upper panel to keep the original editor accessible. Use **Collapse** or the Controls menu to hide or restore the panel. Drag a slider, click its numeric value to type an exact number (Enter applies, Escape cancels), click anywhere in a choice field to open its themed dropdown, and right-click a control to restore its default. **Import WAV...** is the single entry point in the toolbar, including when the upper Controls are collapsed. Choose a source, bank and analysis method in that dialog, then click **Import and analyze**. Dropping a WAV into the editor uses the selected bank and method. The selected path saves with the project. **Pad space** is under **Levels and transitions**. Original host parameter indices are retained, including automation envelopes.

## Play Strex

Expand the graphic editor to 820 × 920 to see the upper parameter panel and resonator editor together, or 820 × 536 for the compact editor alone. Play MIDI notes **50, 57, 61, 64** together for four seconds, then move to **54, 59, 62, 66**. The footer shows held notes and active voices, including release tails. **Pads only** isolates the stereo ensemble. **Mix** combines the pad and body at the Dry and Wet levels. No map is required for the pad itself.

| Footer preset | What to listen for |
| --- | --- |
| Air choir | Two strings seven cents apart. Hold a chord to hear their beating shift. |
| Fifth cloud | A drifting fifth above each root, a slower attack and a long diffuse tail. Try playing just two notes. |
| Glass tide | A brighter octave pair with a faster swell and more upper harmonics. |

### Routing

Click **Routing** at the bottom right of the Pads footer to expose seven independent, persistent switches. Click **Amp** or **Strings** to return to editing the instrument.

- **MIDI play** enables MIDI-triggered Strex voices and internal performance modulation. Switching off releases the active voices and resets internal performance state.
- **MIDI thru** independently forwards ordinary MIDI downstream. BOAR's companion automation messages are still consumed locally.
- **FX to BOAR** routes the selected external audio/excitation source (including the excitation WAV and noise) into BOAR.
- **FX dry thru** passes the original unprocessed track audio at the Dry level.
- **Strex direct** includes the Strex instrument in the dry output.
- **Strex to BOAR** sends Strex into the resonator bank and enables bridge feedback when configured.
- **BOAR wet** includes the processed resonator output.

For MIDI instrument only: enable MIDI play and Strex direct, disable FX to BOAR and FX dry thru. Enable Strex to BOAR and BOAR wet if a resonating body is desired. For an audio effect only: turn MIDI play, Strex direct and Strex to BOAR off, enable FX to BOAR and BOAR wet, and set FX dry thru according to the desired dry mix. For hybrid operation enable both sources. The monitor buttons still audition the relevant enabled path; Mix respects Dry and Wet. All switches default on and save with the project or native full REAPER FX preset. Existing automation indices are retained.

Factory resonator demos are no longer included. Import a WAV or create a manual A/B bank under Tuning.

### File presets and WAV selection

Install [BOAR + Strex Files.lua](BOAR%20%2B%20Strex%20Files.lua) in REAPER's Actions list: Actions → Show action list → New action → Load ReaScript, select the Lua file, then Run. Keep this single deferred helper running while using file dialogs. It has no extension dependencies. If REAPER is too old for the native Save dialog, the helper asks for a full path. The plugin otherwise works without the helper, including WAV drag-and-drop and factory presets.

Click **Save file** in the Pads footer to save a named `.strexpads` file anywhere, or **Load file** to recall it in any instance. The file stores both Amp and Strings pages, Pad space, Bridge return, Sympathetic, Matrix amount and every coupling link. It does not contain WAV audio, resonator maps, Wet/Dry mix or MIDI routing. The three factory choices and any occupied legacy project slots remain in the dropdown for backward compatibility; recall a legacy slot and save it to a file to migrate. Empty slots no longer appear. Current settings continue to save in REAPER projects independently of the helper.

### Draw your own resonator

Play MIDI or feed audio, close Audition and select **Pitch**, **Gain** or **Q**. Drag in the graph. Drawing in a blank slot activates it at the most recent note including pitch bend, or 440 Hz before the first note. The first stroke expands a two-point manual bank to 257 editable points. Other slots retain their curves. A Pitch stroke also works on a manual Absolute target.

While dragging you hear the selected wet resonator at the cursor position. Release to restore the mix and normal playhead. Use **Body only** to keep monitoring the bank. Drawing uses the existing input. If silent, check for a held note or incoming audio, a muted slot, Freeze tail or MUTE ALL.

## Bridge and coupling in BOAR + Strex

Open **Matrix** at the right of the Pads footer. **All channels** is now at the top right. Create a manual A bank under Tuning or import a WAV, choose **Body only**, hold a chord, select source A01 and drag the A02 dial upward. Compare with **Matrix amount** at zero. Nearby pitches tend to exchange energy more audibly.

- **Bridge return** blends a bounded share of the Modal or Coupled body signal back into each vibrating string on the next sample. Listen in **Pads only** to hear the strings change. Pad space still feeds the body, so it can color the return.
- **Sympathetic** sends each note a share of the other sounding notes, including notes in their release stage. Try overlapping notes with a long Amp release. Silent, unused voices do not ring. This works even with an empty body.
- **Matrix amount** scales all dial links. Use **Modal** for just your custom links. **Coupled** adds its existing adjacent pairs. Filter and delay slots cannot participate. Freeze tail suspends matrix exchange and bridge return.

Choose a source resonator using the Source dropdown, which opens an 8×8 slot picker. In the regular editor, the resonator range dropdown selects 01–16, 17–32, 33–48 or 49–64. Choose source bank A or B independently of the destination bank. The 8×8 dial grid shows all 64 destinations in the selected destination bank; the selected source's self-link is disabled. Each dial connects the selected source and its destination in both directions. Drag vertically, hold Shift for finer adjustments or right-click to erase. Selecting the opposite endpoint shows the same link, not a duplicate. Up to 128 links can connect any of the 128 slots. The active count excludes links with missing, muted or inactive endpoints. Cross-bank links allow energy to reach the audible bank even when the other bank is faded out. Clear links asks for confirmation.

Bridge return and Sympathetic start at zero. Matrix amount starts at 0.50 with no links. The controls live in the graphical editor and save with the project. They have no additional host automation lanes.

## Shape the sound

- **Amp** has two independent ADSRs per voice. Amp shapes the audible level and Drive shapes the force sustaining both strings. A short Drive release with a long Amp release lets the string decay on its own. Noise controls the filtered random component alongside a periodic drive. Brightness changes filtering and high-frequency damping.
- **Strings** sets the second string's ratio and cent offset. The buttons select exact ratios. Detune stacks with the ratio. Drift moves the two pitches independently. Width goes from mono to separated strings before diffusion. Overtones changes the harmonic drive. String sustain controls loop losses. Body sustain scales BOAR's base Q; for analyzed banks the factory setting is neutral.
- **Pad space** controls a stereo four-delay diffusion network. Space decay sets approximate decay time. **Freeze tail** holds energy in this network and in currently ringing Modal and Coupled slots. Engage it after a chord, then release the keys. New direct notes still play. Unfreeze to feed those paths again. Moving maps, mutes and crossfade can change the audible frozen sound. Freeze is temporary. MUTE ALL clears the tail.
- **Body only** isolates the processed output. Create a manual bank under Tuning or drop a WAV. Try filtering the pad through a sustained vowel, metal bowl or bell. Switch to Mix and adjust Wet. Pads drive one shared BOAR body in stereo. Enable Strex to BOAR under Routing for bidirectional bridge coupling.
- Eight notes share 16 fractional-delay string loops. A new note reuses the same key, then prefers idle voices, quiet releases and finally the oldest held note. Very low pitches are limited by 16,380 samples per loop. The pitch wheel, expression (CC11) and sustain pedal (CC64) are shared across accepted channels. Use the Strings page for bend range. Leave BOAR MIDI modulation off unless the body should also follow MIDI.
- The pads play independently of the legacy pluck in BOAR's Body panel. Keep the legacy MIDI string off to avoid a second attack. The footer controls save with the project. Pad space uses host parameter 64.

## Import a WAV

The `fft` branch replaces the previous analyzer. Re-import WAVs into a fresh instance; old project/map compatibility is not supported by this branch.

A map supplies changing frequencies and strengths, while an exciter supplies audio. Open **Import WAV...** in the toolbar, choose the WAV (requires the file helper), bank A or B, and analysis method, then click **Import and analyze**. Dropping a WAV into the editor uses the same bank and method without the helper. Analysis advances during processing. Save the current maps first. Loading A resets shared mode controls and pairings; loading B replaces B and its own curves. Dropping on Excitation loads an audio loop instead. Select the audible bank with Crossfade A to B; Edit A/B alone does not change the mix.

For live track excitation, enable FX to BOAR; for Strex excitation, enable MIDI play and Strex to BOAR. Use BOAR wet and the Wet level. **Map tones** are reference tones, not the processed source.

### Analysis modes

| Mode | Use |
|---|---|
| Hybrid (default) | Up to 48 narrow tracks plus 16 broad residual bands; useful for complex material. |
| Modal | Up to 64 prominent narrow modes, with damping inferred from stable decay or spectral width. Best with isolated strikes and free-decaying tails. |
| Spectral envelope | 16 broad logarithmic bands with fixed low Q; useful for vocal or wind coloration. |
| Spectral motion | Up to 64 moving spectral peaks with phase-assisted tracking and a nominal Q of 60. Best for creative motion. |
| Body estimate | Up to 24 fixed-frequency, broad resonator bands inferred from relative harmonic amplitudes across pitched frames. Best for isolated monophonic instruments playing multiple notes. |

Analysis uses approximately 170, 43 and 11 ms Hann windows below 400 Hz, from 400–3000 Hz and above 3000 Hz respectively; FFT sizes adapt to source sample rate. Frame spacing starts at 5 ms and increases to keep a maximum of 4096 frames. Mono and stereo are supported; stereo magnitude is energy-combined rather than downmixed. Phase estimates are used only when sufficiently consistent with the interpolated peak.

Tracks are matched by predicted pitch and level, with competing matches resolved by cost and short gaps repaired. After the scan, modes are ranked by integrated energy, persistence and prominence, with weak tracks rejected and the first modes selected to represent approximately 99% of the retained score (minimum four where available). Spectral motion retains all detected ranked slots. Hybrid broadband estimation integrates spectral power outside a soft mask around narrow peak lobes; it is an approximate residual-power estimate, not exact source/excitation separation. Modal damping has a slot-wide baseline from a sufficiently sustained falling amplitude run, with a window-corrected bandwidth estimate as fallback. A separate time-varying Q map incorporates local estimates, with smoothing and a fallback to the slot baseline. Modal and Hybrid do not recycle old narrow slots for unrelated modes; Spectral motion can recycle them. No arbitrary source recording uniquely determines a physical impulse response; the analyzer is not blind deconvolution.

Q is measured independently of the drawn Q lane and saved with the project. Sharpness 60 and the default Body sustain leave measured Q unchanged; other settings scale it. The original pitch, gain and Q editing lanes remain additive adjustments. Imported resonator slots are ordered by importance rather than by initial frequency.

### Body estimate (excitation-aware import)

FFT v3.6.0 identifies itself as **JS: BOAR + Strex (FFT)** in REAPER. Click **Import WAV...**, choose the source and bank, select **Body estimate**, then click **Import and analyze**. All five methods are visible in the dialog. The version label is in the dialog.

Use **Body estimate** instead of Modal or Hybrid for a sustained pitched instrument such as violin. The analysis estimates a fundamental from the harmonic lattice, rejects ambiguous or weakly harmonic frames, removes a fitted per-frame level and broad spectral tilt, and pools the remaining relative harmonic amplitudes in 24 logarithmic absolute-frequency bands from 100 Hz to 12 kHz. Long repetitions of one pitch receive diminishing weight. Bands are smoothed locally and unsupported extremes are not extrapolated. The imported map starts from fixed resonant frequencies and nominal broad-band Q; supported local fits can then adjust frequency and Q. Its strengths can evolve slowly if repeated same-pitch observations provide adequate evidence. It is a relative coloration proxy, not a calibrated physical transfer function.

For best results, record one instrument with the same microphone position, playing several distinct pitches or a scale, avoiding chords and strong room effects. A single note provides sparse harmonic samples; pitch diversity reported in Map is a coverage indicator, not a confidence probability. If no sufficiently harmonic frames are found, the previous map remains intact. Per-note bowing spectrum, source tilt and body response are not uniquely separable from output-only audio; even a scale cannot establish a true impulse response without excitation assumptions.

On a Body estimate bank, see the excitation–resonance reconstruction section below for inverse-filtered excitation, independent reconstruction and reconstruction error.

### Automatic response calibration (FFT v3.2.0)

Imported modal resonators now have unity gain at their individual center frequencies before map strength and user gain are applied; the imported Bandpass algorithm likewise uses its actual unity-peak biquad instead of an energy boost and reduced Q. Manual/creative resonators retain their former normalization. Higher Q still rings longer, but no longer increases steady-state center gain by itself.

Body estimate additionally fits the sum of the real-output modal transfer functions to the estimated envelope. It uses 96 logarithmic frequency samples, nonnegative bounded per-mode gains, confidence weights, and up to 100 projected-gradient iterations with backtracking. Both real and imaginary responses are included so overlap and phase cancellation matter. The supported target is normalized to a nominal maximum of 0.65, not to an absolute measured acoustic sensitivity. Relative and Absolute balance retain these fitted strengths; Uniform deliberately discards them. The body fit uses nominal Q without the pad-sustain multiplier. Other imported maps retain their existing map normalization, with individual center-gain correction.

Map displays **Target** and **Fitted (reference)** curves for fitted bodies, plus confidence-weighted RMS magnitude error in dB before and after optimization. This reference is saved with the bank. It is computed at import at the host sample rate, using the default uncoupled Modal algorithm, nominal Q, all fitted modes, neutral tuning/gain edits and the mono response. The graph is not a live measurement; changing Q, mode count, algorithm, tuning, stereo width, coupling, sample rate, saturation or automation can change the actual response. Reimport to regenerate the reference at a different sample rate.

To listen to the calibrated body, select Body estimate in Import WAV, reimport, then choose Live resonators. Start with Modal, Q 60, Strength contrast 1, Relative, 64 modes, zero transpose/drift and no coupling. Use an independent exciter, Wet 100%, Dry 0%, and adjust output trim. Calibration makes the wet response intentionally less aggressive; it does not automatically change the user's mix or output gain.

The Python numerical reference compares a synthetic envelope against the analytic fit and checks its complex response against the direct recursive impulse response. It is not a host execution test.

### Time-varying body response (FFT v3.3.0)

Body estimate now automatically fits slow changes in coloration, without adding another import method or control. The stationary response is still the prior. The analysis retains harmonic observations at roughly 20 ms intervals; each observation is compared with other observations in the same rounded pitch bin, excluding itself. This suppresses coloration differences caused solely by sampling different notes. Local evidence is pooled within a ±180 ms triangular window, smoothed in frequency, shrunk according to support, and corrected for residual common level. The log-amplitude target change is limited to about ±6 dB. Sparse evidence, small deviations and the file endpoints return to the stationary target.

The fit uses up to 256 keyframes, nominally 120 ms apart (long recordings use wider spacing), and up to 18 bounded projected-gradient iterations per keyframe. The cost includes the complex modal-bank magnitude error, a penalty for deviation from the stationary gains, and a penalty for deviation from the previous keyframe. In v3.3.0 poles remained fixed; v3.4.0 adds the constrained pole search described below. There is no optimization in the sample-processing callback. No-motion keyframes use the stationary weights exactly. Endpoint tapering reduces discontinuities in free-loop playback. Missing observations retain the body rather than imposing source silence. The excitation diagnostic follows the evolving fitted network (v3.6.0).

Map's existing Target / Fitted curves now show the interpolated reference at the selected mode's current source cursor. The footer reports how many keyframes have significant target motion, the maximum target-band change in dB, and the confidence-weighted RMS fit error across keyframes. These are import-time, nominal mono response estimates, not measurements of the automated wet output. Interpolating reference magnitudes is an approximation between keyframes. The fitted map and reference curves persist in the project; source diagnostic audio still requires reimport after reopening. Reimport older Body estimate maps to obtain the evolving fit.

A recording with distinct physical changes at repeated pitches is a useful test. A violin scale with constant body response should largely retain its stationary coloration; a moving mute, hand pressure or changing cavity at a repeated pitch may produce detectable changes. Bow position, pressure and other excitation changes can still masquerade as body motion. Output-only analysis cannot prove which physical mechanism caused the change, and the estimator deliberately does not infer fast transients.

### Time-varying pole model (FFT v3.4.0)

Body estimate now fits local resonance frequency and Q as well as strength. The global calibrated body remains the prior; two bounded coordinate-search sweeps test changes to each sufficiently supported pole against the local spectral target, using the complex sum of the real-output filters. Each trial changes frequency or Q independently, evaluates the magnitude residual and penalties for departure from the reference and previous keyframe, and accepts only a cost reduction. Gains are refitted after accepted changes. Weak modes and modes without repeated-pitch evidence in adjacent frequency bands are excluded from pole motion. The search limits frequency to ±0.075 natural-log units (about ±130 cents) and Q to a factor of 1.5 in either direction. Actual damping follows the fitted frequency and Q; these are effective fitted poles, not direct measurements of a physical instrument's damping.

The map stores frequency and measured Q trajectories along with fitted gains. Parameters interpolate between the approximately 120 ms keyframes; normal live coefficient smoothing and user automation still apply. No extra import controls are required. The Map footer reports pole-motion keyframe count, maximum frequency displacement, maximum absolute Q ratio and fit RMS. Unsupported regions and endpoints remain at the global model. The v3.4.0 pole fit alone does not estimate physical coupling coefficients, and neither moving poles nor excitation changes are uniquely identifiable from an output-only recording.

Quiet WAVs are now normalized internally for analysis, with source amplitude retained in the non-body map and audition audio unchanged. When the harmonic lattice is insufficiently reliable, Body estimate uses a stationary pitch-independent spectral-envelope fallback, indicated in Map. This supports mixed or polyphonic recordings without claiming to recover separate instrument bodies or moving poles. Digital silence, unsupported format, short/empty WAV and insufficient body-band energy have distinct errors.

### Time-varying resonance coupling (FFT v3.5.0)

Body estimate now optionally fits effective coupling between neighboring body resonances after the local gain and pole fits. It chooses up to 12 disjoint adjacent pairs per bank from the global response, and tests eight signed rates per supported keyframe. A trial evaluates the exact complex transfer of a pair with state rotation preceding the damped pole update, combined with the response of the rest of the bank. Regularization penalizes large rates and changes from the previous keyframe. The fitter accepts only a meaningful reduction in its objective. Weak, unsupported, no-motion and spectral-fallback regions retain zero fitted coupling. Rates are bounded by modal spacing, damping and 600 radians/second. The model is intentionally sparse, not an unrestricted estimate of the physical coupling matrix.

The fitted rates are interpolated along the source timeline and smoothed over 30 ms at playback. The rotation is orthogonal in both stereo channels: it redistributes existing resonator state energy rather than multiplying it. Subsequent damped pole updates dissipate energy. The fitted network operates on active Modal resonators within each bank; it is disabled in browser/solo audition and drawing preview. Existing manual matrix links remain independent and can be combined with it. The Matrix toolbar has a single **Fitted coupling: On/Off** switch (on by default) for comparison. No new import options are required. The fitted rates and pair identities are saved with the project; reimport to generate coupling for older maps.

Map's reference curve includes fitted coupling, and its footer reports the number of keyframes with accepted coupling. This is the import-time nominal reference, not a measurement with manual matrix links, later modulation or other synthesis algorithms enabled. Fitting a magnitude envelope cannot uniquely identify true mechanical coupling or recover the original excitation phase, so these are effective response-model coefficients. Overlap and beating may sound different, but their fidelity to a real instrument must be assessed by listening.

The numerical reference in `tests/coupling_reference.py` verifies the pair's analytic response against its recursive impulse response, the signed rate search against synthetic targets, and non-increasing unforced state energy with changing rotation rates. This is not a REAPER runtime test.

### Excitation–resonance reconstruction (FFT v3.6.0)

Body estimate now uses a bounded complex inverse of the fitted modal network instead of the old attenuation-only coloration mask. Each Hann-windowed, 75%-overlapped frame evaluates the frozen-time response at its center, including calibrated mode gains, moving poles and disjoint fitted coupling pairs. The inverse is H* / (|H|² + lambda²), with an 8x amplitude boost ceiling and stronger regularization outside the modeled frequency range. The same Hermitian inverse processes both stereo channels. Overlap-add produces a continuous estimated excitation.

An independent forward pass drives the time-varying modal recurrence with that estimated excitation at the WAV sample rate, with zero initial state and coefficient updates every 32 samples. This is not a multiplication of the inverse spectrum by the same transfer function. It uses the imported map and fitted coupling at nominal settings, not the live effects chain, user modulation, manual coupling, stereo-width setting, dry mix, or Strex. The forward pass and inverse calculation run in bounded analysis blocks. The source and three diagnostic results share a common playback gain and playback position; the inverse does not overwrite the source WAV.

Under **Map → Listen**, Body estimate provides:
- **Source WAV** — original recording.
- **Excitation estimate** — regularized inverse-filtered signal.
- **Reconstructed WAV** — independent time-domain modal render driven by that excitation.
- **Reconstruction error** — source minus reconstruction, replacing the former Removed coloration diagnostic.

The footer reports error energy relative to the source in dB (more negative is closer), excitation RMS relative to source, and the number of coupled keyframes. A low reconstruction error is evidence that the inverse and nominal forward model can reproduce the recording, not proof of a physically correct excitation or body. An inverse can compensate for a poor model by producing an unnatural excitation. Test a different, independent exciter for musical usefulness. Diagnostics are limited to 262144 source samples and must be regenerated after project reopen. Non-body analysis retains the existing spectral projection and residual audition.

The executed reference test (`tests/reconstruction_reference.py`, NumPy) uses a known stereo excitation, moving poles and signed coupling. It yields approximately -25.0 dB reconstruction error relative to source and -13.5 dB excitation error relative to known input. REAPER runtime validation is still required.

### Analysis diagnostics and A/B listening

After importing, select **Map** and click a track. The status line gives the selected slot's center frequency, baseline and current measured Q, approximate T60 decay time, estimation method (Body band, Dual pole, Pole fit, Decay, Width, Broad or Nominal), and frame coverage. Coverage is an observation statistic, not a calibrated confidence probability. The separate measured Q timeline is stored with the project; drawn Q edits remain independent. The new FFT-seeded rank-one complex pencil refines Q only on stable falling intervals: a Hann-windowed complex projection of the raw signal is fitted to a single complex pole using both channels. It requires at least eight observations, coherence above 0.98, decay, plausible frequency and a Q within fourfold of the initial estimate. Accepted slots display Pole fit; others retain their original decay/width estimates. A second, rank-two complex recurrence fit tests whether a narrow peak hides two damped modes. It estimates the two eigenvalues of the companion matrix and fits complex amplitudes to both channels. The split is accepted only when both poles decay, lie near the FFT carrier, have plausible Q and sufficient relative power, reduce one-step prediction error by at least 85%, and do not duplicate other detected tracks. It requires a spare resonator slot. The two frequencies and damping estimates apply near the fitted time interval, with 40 ms fades; the original track's amplitude-squared is shared between them. Accepted slots display Dual pole. This is a bounded order-two least-squares method, not a full arbitrary-order matrix pencil/SVD solver, and it cannot identify violin body poles from continuous bowing alone.

Click **Map** in the resonator editor. A single **Listen** selector above the frequency plot is visible even when the upper Controls panel is collapsed. It offers live resonators, map tones, their combination, and the three diagnostic modes below. Leaving Map returns to live resonator playback:

- **Source WAV**: the imported stereo recording.
- **Captured spectrum**: a phase-preserving STFT projection around the retained narrow frequency tracks.
- **Residual**: source minus that projection. This includes broadband content, deliberately excluded even in Hybrid, as well as untracked tonal content and projection error.

These three choices loop the same diagnostic segment at matched gain, independently of the effect mix, MIDI or filter settings. Use Edit A/B to select the imported recording. Switching between the three choices on the same bank keeps playback position. The diagnostic segment is limited to 262144 source frames (about 5.46 seconds at 48 kHz). For other analysis modes, the Map footer displays residual energy relative to source in dB and whether the diagnostic is truncated. Body estimate instead shows pitch-bin count, F0 span and voiced observations. Lower residual energy means more of this segment is covered by the narrow-track projection, not necessarily a better physical resonator model. Envelope-only analysis has no narrow modes, so its captured spectrum is silent by design.

The diagnostic is not an independent sinusoidal resynthesis: it uses the source's complex spectrum, so it cannot verify that BOAR's standalone resonator playback reproduces the sound. The diagnostic audio is transient; re-import after reopening a project to audition it. The measured Q and track statistics persist.

For violin, compare Modal/Hybrid first, then Spectral envelope. Strong captured harmonics with little tonal residual do not prove that violin body resonances have been identified: the bow and strings may dominate the recording. Broad envelope mode is often more suitable for extracting coloration from a sustained note.

## Mix and sample dynamics

Under **Levels and transitions**, set **Dry** and **Wet** independently from 0 to 100%. Negative Dry (−1) follows 100% minus Wet for the original crossfade. Check Dry when reopening older projects because some may recall reserved parameter 63 as zero. Audition bypasses both levels for full wet monitoring.

For imported maps, **Relative** uses one bank-wide peak energy reference, retaining quiet sections and decay instead of renormalizing every frame. **Absolute** uses recorded spectral amplitude; **Uniform** equalizes present modes. Keep Strength contrast at 1 to preserve the extracted envelope. These are estimates of spectral level, not calibrated physical transfer-function gain.

## Edit the sound

- **Map** shows original frequency tracks on a log scale. Click a line or one of the 64 numbered slots across four pages. The orange line follows the selected slot on the displayed source.
- Drag the five horizontal controls for level, rate multiplier, cycle offset, Q multiplier and transposition. Right-click a control for its default. Try Rate × −1 for contrary motion or 0 for a fixed slot. The global Modes setting enables the first N slots.
- **Pitch**, **Gain** and **Q** let you draw per-slot offsets across sample time. Center is neutral. In Offset st mode, Pitch spans ±24 semitones, gain ±24 dB, Q ±4 octaves. Blue shows the source level. Right-click the graph to clear that curve. Reset clears all edits for the selected slot.
- **Relative** normalizes imported maps once across the whole bank (manual banks retain active-vector normalization). **Absolute** uses recorded spectral amplitudes for imported maps. **Uniform** equalizes present peaks. Contrast exaggerates differences above 1. Spread expands frequency spacing around 440 Hz.
- **Crossfade** under Large jumps feeds the outgoing and incoming filters from the live exciter and fades between them over 5–3000 ms. Further jumps during the fade retarget the incoming filter. One extra voice per mode bounds CPU use. Try 250 ms for abrupt map changes.
- **Leave ringing tails** lets the previous filter decay on frequency jumps above roughly 1.7 semitones. Each slot keeps one outgoing voice. A later jump can replace it. Glide smooths the active frequency and Q.

## Arrange movement

Position is relative to the loop region. Keep Loop end above Loop start. Manual position reads the slider directly plus mode offsets. Free modes restart with playback. Project loop derives phase from project seconds, anchor and current rate. Changing rate in this mode can jump position. Use free modes for continuous rate changes.

For repeatable movements, click **Sequence**, draw a position curve and enable **Project sequence**. The bottom is loop start and the top wraps to loop start. The 257-point curve repeats every Sequence length seconds relative to Project anchor, including before the anchor. It overrides transport and global rate. Set Position to zero for direct mapping. Right-click to restore a ramp. Per-mode rate scales this phase. Use REAPER envelopes for global controls. Seeking restores project phase, while filter history and drift depend on previous audio processing.

## Crossfade between two sounds

Try a sustained chord through a bell and a bowed string. Import the bell into bank A. After it finishes, open Import WAV again and import the string into bank B. You can also create manual A and B banks under Tuning.

1. Automate **Crossfade A to B** from 0% to 100% for an equal-power fade. Open **Fade** in the graphical editor for pairing and overrides.
2. **Follow A** samples both maps at the same percentage, even with different durations. A sets the traversal time. Try **Independent** and set B to a fixed position while A moves, or automate B position separately.
3. The top row selects an A slot. The bottom B row shows its partner. Click a different B number to swap the two assignments. Solo the A slot while choosing a partner by ear. **Reset pairing** restores numerical order.
4. Drag the percentage bar beside **Follow** to pin the selected pair to a specific crossfade amount. Click **Follow** to return that pair to global automation. Try keeping the bass on A while the upper modes move toward B.
5. **Edit A** and **Edit B** select the source for Map, Pitch, Gain and Q. Each map keeps its own curves. The five controls above the graph affect the pair together. Reset clears those controls, the local crossfade override and the selected side's curves. **Remove B** returns to A alone.

## Animate the crossfade

Both maps must be loaded. Under **Controls → Crossfade**, choose a motion source.

| Motion | Behavior |
| --- | --- |
| Off | Use the Crossfade A to B slider directly. |
| Sine | Move from A to B and back once per period. |
| Wander | Move smoothly between deterministic random targets. The period sets the time between targets. |
| Drawn | Click the Fade tab and draw one cycle. Bottom is A and top is B. Right-click restores a triangle. Match the ends for a smooth loop. |

**Motion depth** blends from the manual slider value at 0% to the full motion at 100%. A pinned pair ignores motion until you click Follow. **Mode phase spread** offsets each pair's clock. This is independent of Time dispersion, which changes where each pair reads its sample.

**Free** runs while BOAR processes audio. **Project** follows project seconds relative to Project anchor, including after seeking. Freeze holds automatic crossfade phase as well as map traversal. Releasing it in Project mode rejoins the current project time. The position Sequence and Crossfade curve have separate periods. Try 16 and 37 seconds for slowly changing combinations.

## Tune individual resonators

Exit Audition, select a numbered slot, and open **Tuning** between Q and Map. Choose Edit A or Edit B. The selected source owns its tuning mode, target, semitone offset, mute and pruning. B tuning follows its native track when pairings change. Each source has a separate Undo apply. BOAR tunes the two sources before crossfading between them. Edit selects the controls, so set Crossfade to 0% or 100% to hear the endpoint, or use Hear A/B in Audition.

- **Relative** keeps the existing behavior. Pitch st offsets the source in semitones. +12 doubles the frequency.
- **Absolute** locks the slot to the target Hz, ignoring pitch edits, transpose, MIDI pitch, drift, spread and glide. The map still determines activity, strength and Q. Silence in the track remains silent.
- **Anchored** places each source's geometric mean frequency at the target. Only active frames count. A and B are centered separately before crossfading, preserving each one's pitch intervals. Global transpose, pitch modulation, drawn pitch edits and glide still apply. Spread and the slot semitone offset are bypassed.

Drag the logarithmic target bar or use the increment buttons for 0.1 Hz precision. **Use center** copies the original center from the selected A/B track. **Use live** captures the current slot frequency. The display shows the requested target, source center and current tuned frequency. Normal sample-rate limits and delay-length limits still apply. The exciter keeps its original note.

Older shared tuning settings are copied to both sources on load. Replacing a map clears only its own tuning. Slot Reset clears tuning for the edited side and resets shared pair controls. Save a copy before upgrading.

### Tune the whole bank

Open **Tuning**, select a reference slot and set its mode and value. Select **Edit A** or **Edit B**. Under **Apply to A** or **Apply to B**, choose one operation.

- **Mode only** changes the mode across the bank while retaining each slot’s target and offset. Unset targets start at the selected map’s own slot centers, or 440 Hz for empty tracks.
- **Keep ratios** applies Absolute or Anchored and scales source centers around the selected target. Edit A uses A centers and Edit B uses paired B centers. For example, moving a 100 Hz center to 150 Hz moves a 300 Hz center to 450 Hz. Empty tracks are skipped and limits are reported.
- **Same Hz** copies the mode and target to every slot. In Relative mode **Same offset** copies the semitone offset instead.
- **Undo apply** restores the tuning from immediately before the last operation. It is a temporary snapshot. These edits do not link the slots permanently or unmute removed tracks.

## Automation setup

BOAR itself accepts global automation and has hidden shared Pitch, Strength and Q parameters per pair. The companion controls A and B independently before crossfading.

Use a REAPER build supporting 256 JSFX parameters. Put BOAR Automation directly above BOAR + Strex in the same track's serial FX chain, after any excitation extractor. Each source has 64 slots with independent Pitch and Strength controls.

In Offset st mode, Pitch spans ±24 semitones and Strength spans ±24 dB. For offsets the midpoint (0.5) means no change. Pitch offsets apply after source tuning, including Absolute, before crossfade and glide. Strength adjusts gain. B lanes follow the original B slot through pairing. A +12 semitone A offset stays at +12 throughout the fade and leaves B unchanged. Use Hear A or Hear B to isolate one side. Existing 2.5 output envelopes including Q apply to both banks.

The companion sends private MIDI SysEx to BOAR. Keep MIDI routing enabled between them. Bypass both together if routing MIDI to external gear, since a bypassed bank cannot consume the messages. Bypassing just Automation restores the base tuning and gain. Each audio block carries a linear ramp from the first to the last value per active lane, sampled at most 32 samples apart. Use smaller audio blocks for fast shapes or sharp steps. The local test host covers the first 16 slots and the generator tests mock the arrange API. Verify all 64 slots in REAPER.

## Draw an absolute pitch sweep

On **Tuning**, the bottom row sets how the selected native slot reads its pitch envelope. The top row sets its base tuning. Use the same units in the wave menu and BOAR. The script writes a normalized envelope and cannot switch the slot's mode. Changing units reinterprets every existing item on that slot's pitch lane.

| Automation mode | Wave menu unit | Range | Midpoint |
|---|---|---|---|
| Offset st | st | ±24 semitones | No shift |
| Hz | Hz | 12–20,000 Hz | 440 Hz |
| MIDI | MIDI | 7–127, fractional notes allowed | 69 (440 Hz) |

For a four-second sweep, choose **Edit A**, slot 1 and **Hz** on the bottom row. Show **BOAR A 01 Pitch** via the track’s Trim button. Start with a flat envelope at 0.5, click the lane and select two envelope points four seconds apart. Run **BOAR Wave Menu → Sine** with `Hz,100,2,0,0,128` for two cycles from 340 to 540 Hz.

Absolute automation replaces base pitch while the companion is active, including between items. The default baseline is 440 Hz. Bypass the companion to restore base tuning. Map activity, pruning, crossfade, shared legacy envelopes and sample-rate limits still apply. Hz uses a linear scale on each side of 440. MIDI uses normalized value × 138, with the generator limited to notes 7–127.

## Add waves to an existing envelope

1. Select two or more points on one BOAR Automation pitch or strength envelope. The first and last selected points define the duration. The project time selection is ignored. Trim/Read is fine. With SWS installed, hovering an envelope in the arrange view also targets it.
2. Run **BOAR Wave Menu**. Check the slot in the menu header and choose **Sine**, **Square** or **Triangle**. Escape cancels. Match the unit to the slot's bottom Tuning row. Use **st** for Offset, **Hz** for Hz, **MIDI** for MIDI note numbers, or **dB** for Strength. The script cannot read the slot's mode.
3. Set depth, cycles across the selection, starting phase in degrees, fade at each end as a percentage of the selection, and points per cycle. Negative depth inverts the shape. A fade of 10 eases in over the first 10% and out over the last 10%.
4. Run another shape to layer it onto the result. Each pass is one undo step. For example, on a two-second MIDI pitch glide try **Sine** with `MIDI,0.25,10,0,10,128` for 5 Hz vibrato reaching ±25 cents. Layer **Triangle** with `MIDI,1,1,0,0,128` for a slower pitch movement underneath.

These actions sample the existing curve and write the sum as linear points. They keep original point times within the selection, approximate curved segments, and preserve both endpoint values with transitions just inside the span. Save a copy for exact recovery of custom curves. The tools refuse out-of-range sums. They work on plain lanes or within one unpooled, unlooped item at default amplitude, baseline, rate and offset. Avoid selections across item edges.

## Live pairing

Select the audio track and run **BOAR Link**. It inserts the extractor before the first top-level BOAR + Strex and its adjacent automation companion, or appends the pair when no bank exists. An adjacent extractor is reused. The action is undoable. For a manual setup choose the same nonzero Link on the extractor and **Extractor link** under BOAR's Controls → Play and import. Set the map destination separately in the Import WAV dialog. No link is needed for the render workflow.

Audio travels through the normal FX chain. A link number carries settings, a heartbeat and the first eight slot frequencies. Each active pair needs its own number (1–16). The script checks top-level track and master FX across open projects. For containers, take FX or duplicated tracks, verify numbers manually. Linked status confirms activity. Check audio routing separately. A bypassed or sleeping instance may disappear after a quarter second of processing.

Open **Excitation** beside Body with the audition grid closed. Allow at least 820 × 536 pixels for the editor, or 820 × 920 with upper controls. When the companion connects, its settings populate the panel. **Pull** refreshes the panel from the companion. **Apply** sends the panel settings upstream. Use the companion's sliders for automation. Shared controls can take one block to propagate. A linked extractor processes the audio before External or Extract, so leave the bank on External to avoid a second pass if the link drops.

| Source | Use |
| --- | --- |
| External | Pass track input to the bank, including an upstream extractor or sampler. |
| Extract | With no companion, process track input internally. With an active link, accept upstream audio. |
| String | Silence track input and trigger the Body string. |
| Loop WAV | Drop a mono/stereo WAV onto the Excitation panel. |

The preview shows a rolling peak envelope. Dry 100% and Wet 0% monitor enabled dry paths (original track audio and/or direct Strex). To hear the selected excitation through the bank, enable BOAR wet and raise Wet. Turn off Noise exciter and MIDI string when isolating a source. Loop WAV is a fixed-speed, mono audition loop, downmixed from up to 980,000 source frames and saved with the project. It restarts with transport playback. Use an external sampler for MIDI pitching and polyphony. Clear WAV removes only this loop.

### Extraction methods

- **Adaptive LPC** subtracts a 20-tap linear prediction. Detail sets adaptation speed. Try this first on singing or sustained pitched material.
- **Band whitening** balances nine broad frequency bands with bounded gain. Detail sets the amount of equalization.
- **Modal subtraction** rejects eight narrow bands. Standalone it uses harmonics of the root slider. Internal or linked it uses current frequencies in slots 1–8, with a block of control latency. Each slot follows A through the midpoint and B above 50%. It does not fit or invert the entire bank. Higher Detail makes narrower cuts.

Strength blends the residual with the input. Preserve attacks backs off processing on sharp onsets. Texture mixes original material back in. Match compensates excitation level by up to 4×. For a subtraction check disable Match and set trim to 0 dB. Excitation plus Removed then sums to Original.

## Render one excitation and play it through a sampler

1. Put **BOAR Excitation Extractor** alone on the recording track. Leave Link at 0. Start with Adaptive LPC, Monitor set to Excitation and conservative output gain. Compare Original and Removed. This is an estimated residual and can retain some pitch.
2. Render the processed item or stem as WAV. Inspect the level before normalizing. Avoid rendering the downstream resonators into this sample.
3. Load the WAV into a pitch-bending sampler on an instrument track. Set its root note, loop and wheel range there. Insert BOAR + Strex after the sampler, choose **Excitation → External** and **Map → Listen → Live resonators**. Keep MIDI control off on BOAR for a stationary body. If you want body tracking too, route MIDI to both and choose a separate wheel range in BOAR.

## Troubleshooting

| Symptom | Check |
| --- | --- |
| Effect not listed | Install the primary file and required shared include at the paths above; refresh the FX browser. |
| Import WAV file chooser says Run BOAR + Strex Files.lua | Start the file helper from Actions; it services requests from the plugin. |
| MIDI instrument silent | Enable MIDI play and Strex direct, check channel filter, Dry and MUTE ALL. |
| Dry plays but no resonator sound | Load/create a bank; enable FX to BOAR or Strex to BOAR, BOAR wet, and Wet. Check bank mix, mutes and solo. |
| Automation not responding | Put BOAR Automation directly before BOAR + Strex; use the matching bank and pitch unit. |
| Linked extractor not detected | Run BOAR Link on the track; ensure the pair uses one unique nonzero link and is processing. |

## Development

The combined effect is maintained directly. The original BOAR implementation remains available on main; candidate has no separate legacy BOAR effect. See [tests/README.md](tests/README.md) for active and historical test coverage.
