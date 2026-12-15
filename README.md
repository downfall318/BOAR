# BOAR · Bank Of Automated Resonators

**2.7.1 for REAPER** · Resonator bank, optional automation companion and excitation extractor. Feed it a synth, then move through a recording's spectral peaks at any speed. Hold one moment and change the chord underneath it. The A/B recordings supply control data. The separate excitation WAV slot supplies audio.

## Add waves to an existing envelope

Keep the three **BOAR Add** Lua files together with their **shared/boar_envelope.lua** subfolder. In REAPER open **Actions → Show action list → New action → Load ReaScript** and load the three top-level scripts. Assign shortcuts or toolbar buttons for **Add Sine**, **Add Square** and **Add Triangle**. No JSFX update is needed for an existing 2.7.1 installation.

1. Click the BOAR Automation pitch or strength envelope lane in the arrange view. Make a time selection. Trim/Read is fine.
2. Run one shape action. Match the unit to the slot's bottom Tuning row. Use **st** for Offset, **Hz** for Hz, **MIDI** for MIDI note numbers, or **dB** for Strength. The script cannot read the slot's mode.
3. Set depth, cycles across the selection, starting phase in degrees, fade at each end as a percentage of the selection, and points per cycle. Negative depth inverts the shape. A fade of 10 eases in over the first 10% and out over the last 10%.
4. Run another shape to layer it onto the result. Each pass is one undo step. For example, on a two-second MIDI pitch glide try **Add Sine** with `MIDI,0.25,10,0,10,128` for 5 Hz vibrato reaching ±25 cents. Add Triangle with `MIDI,1,1,0,0,128` for a slower pitch movement underneath.

These actions sample the existing curve and write the sum as linear points. They keep original point times within the selection, approximate curved segments, and add tiny boundary guards where space permits. Save a copy for exact recovery of custom curves. The tools refuse out-of-range sums. They work on plain lanes or within one unpooled, unlooped item at default amplitude, baseline, rate and offset. Avoid selections across item edges. The older **Draw Wave** action below creates a new item when desired.

## Play without a recording

1. Send an exciter synth into **BOAR Automation → BOAR**. Update both effects to 2.7 together. For fixed tuning alone you can omit Automation.
2. Close Audition and open **Tuning**. Click **New manual A** twice within four seconds. This replaces A's map, tuning, automation modes and selection flags. **New manual B** does the same for B. Save a copy first if you need the previous map. Existing REAPER items and shared pair settings stay in place.
3. Each fresh bank has 64 sustained modes at 110, 220, 330 Hz and successive harmonics, with progressively softer levels. Each is independently tunable. Start with **Modes** at 1 to hear the first by itself. Set Morph to 0% for A or 100% for B. Select **Edit A** or **Edit B**, choose the slot and adjust its Absolute target. Feed in audio to make it ring.

## Draw an absolute pitch sweep

On **Tuning**, the bottom row sets how the selected native slot reads its pitch envelope. The top row sets its base tuning. Use the same units in Draw Wave and BOAR. The script writes a normalized envelope and cannot switch the slot's mode. Changing units reinterprets every existing item on that slot's pitch lane.

| Automation mode | Draw Wave field for A or B | Range | Midpoint |
|---|---|---|---|
| Offset st | A Pitch or B Pitch | ±24 semitones | No shift |
| Hz | A Hz or B Hz | 12–20,000 Hz | 440 Hz |
| MIDI | A MIDI or B MIDI | 7–127, fractional notes allowed | 69 (440 Hz) |

For a four-second sweep, choose **Edit A**, slot 1 and **Hz** on the bottom row. Select the track and run **BOAR Draw Wave** with these ten fields in order.

```text
1,1,A Hz,Sine,100,2,0,440,4,128
```

This draws two cycles from 340 to 540 Hz centered on 440 Hz. For an octave either side of A4, choose **MIDI** and use `1,1,A MIDI,Sine,12,2,0,69,4,128`. MIDI here means note number. It sends no notes to the exciter. For a steady pitch set amplitude to zero.

Absolute automation replaces base pitch while the companion is active, including between items. The default baseline is 440 Hz. Bypass the companion to restore base tuning. Map activity, pruning, morph, post-morph legacy envelopes and sample-rate limits still apply. Hz uses a linear scale on each side of 440. MIDI uses normalized value × 138, with the generator limited to notes 7–127.

## Draw precise automation items in the REAPER arrange view

Use a REAPER build supporting 256 JSFX parameters. Install **BOAR Automation.jsfx** and update **BOAR.jsfx** together. Put BOAR Automation directly above BOAR in the same track's serial FX chain, after any excitation extractor. Update BOAR Link if you use it. Load **BOAR Draw Wave.lua** from Actions → Show action list → New action → Load ReaScript.

The companion has 256 hidden FX parameters. Each source has 64 slots with independent Pitch and Strength controls. The action creates only the requested envelope.

1. Select the BOAR track. Drag a time selection over the passage. Without a selection the script starts at the edit cursor and defaults to one second.
2. Run **BOAR Draw Wave**. Choose the Automation instance on the track (1 = first companion), slot 1–64, a source and parameter (such as A Pitch, B Hz or B Strength), and Sine, Triangle, Square, Saw or Ramp.
3. For a one-second pitch sweep enter amplitude 5, cycles 1, phase 0, offset 0, seconds 1, points per cycle 128. It starts at center, reaches +5 semitones at 0.25 seconds and −5 at 0.75 seconds. Seconds 0 uses the full selection. The dialog remembers previous entries.
4. Run again on A Strength for the same slot. Try amplitude 6 dB, offset −6 dB and phase 90° for a pulse from 0 down to −12 dB.
5. Move, trim, loop or edit the automation item in REAPER. The script refuses overlapping items on the same lane. If an envelope is hidden, show the track’s FX envelopes. Use a neutral baseline outside the item.

In Offset st mode, Pitch spans ±24 semitones and Strength spans ±24 dB. For offsets the midpoint (0.5) means no change. Pitch offsets apply after source tuning, including Absolute, before morph and glide. Strength adjusts gain. B lanes follow the original B slot through pairing. With both peaks present, a +12 semitone A offset contributes +6 at 50% morph and zero at 100% B. Use Hear A or Hear B to isolate one side. Existing 2.5 output envelopes including Q still apply after morph.

The companion sends private MIDI SysEx to BOAR. Keep MIDI routing enabled between them. Bypass both together if routing MIDI to external gear, since a bypassed bank cannot consume the messages. Bypassing just Automation restores the base tuning and gain. Each audio block carries a linear ramp from the first to the last value per active lane, sampled at most 32 samples apart. Use smaller audio blocks for fast shapes or sharp steps. The local test host covers the first 16 slots and the generator tests mock the arrange API. Verify all 64 slots in REAPER.

## Emergency mute and body tuning

Click the red **MUTE ALL** button at the top left, or select **Action → MUTE ALL**. This silences both outputs, including dry audio, clears ringing and held MIDI state, and stops the internal sources. Click **RESUME** to fade back in over 10 ms. Continuous sources can sound again immediately on resume. This is a temporary local mute. Other tracks, MIDI thru and downstream effects continue.

### Tune the whole bank

Open **Tuning**, select a reference slot and set its mode and value. Select **Edit A** or **Edit B**. Under **Apply to A** or **Apply to B**, choose one operation.

- **Mode only** changes the mode across the bank while retaining each slot’s target and offset. Unset targets start at the selected map’s own slot centers, or 440 Hz for empty tracks.
- **Keep ratios** applies Absolute or Anchored and scales source centers around the selected target. Edit A uses A centers and Edit B uses paired B centers. For example, moving a 100 Hz center to 150 Hz moves a 300 Hz center to 450 Hz. Empty tracks are skipped and limits are reported.
- **Same Hz** copies the mode and target to every slot. In Relative mode **Same offset** copies the semitone offset instead.
- **Undo apply** restores the tuning from immediately before the last operation. It is a temporary snapshot. These edits do not link the slots permanently or unmute removed tracks.

### Tune individual resonators

Exit Audition, select a numbered slot, and open **Tuning** between Q and Map. Choose Edit A or Edit B. The selected source owns its tuning mode, target, semitone offset, mute and pruning. B tuning follows its native track when pairings change. Each source has a separate Undo apply. BOAR tunes the two sources before morphing between them. Edit selects the controls, so set Morph to 0% or 100% to hear the endpoint, or use Hear A/B in Audition.

- **Relative** keeps the existing behavior. Pitch st offsets the source in semitones. +12 doubles the frequency.
- **Absolute** locks the slot to the target Hz, ignoring pitch edits, transpose, MIDI pitch, drift, spread and glide. The map still determines activity, strength and Q. Silence in the track remains silent.
- **Anchored** places each source's geometric mean frequency at the target. Only active frames count. A and B are centered separately before morphing, preserving each one's pitch intervals. Global transpose, pitch modulation, drawn pitch edits and glide still apply. Spread and the slot semitone offset are bypassed.

Drag the logarithmic target bar or use the increment buttons for 0.1 Hz precision. **Use center** copies the original center from the selected A/B track. **Use live** captures the current slot frequency. The display shows the requested target, source center and current tuned frequency. Normal sample-rate limits and delay-length limits still apply. This tunes the resonance, not the note sent to the exciter.

Older shared tuning settings are copied to both sources on load. Replacing a map clears only its own tuning. Slot Reset clears tuning for the edited side and resets shared pair controls. Save a copy before upgrading.

## Install or upgrade

Download the repository ZIP. In REAPER open **Options → Show REAPER resource path in explorer/finder**. Copy the following into the same directory under **Effects**, keeping the shared subdirectory intact. When upgrading, use the existing BOAR directory so old projects still find it.

- BOAR.jsfx
- BOAR Automation.jsfx
- BOAR Excitation Extractor.jsfx
- shared/excitation.jsfx-inc

The bank and extractor require the shared file. Create **Data/BOAR** under the resource root for the optional WAV menu. Refresh the FX browser. For automatic pairing, copy **BOAR Link.lua** to Scripts and load it in the Actions list using New action → Load ReaScript. No Python is required.

## Render one excitation and play it through a sampler

1. Put **BOAR Excitation Extractor** alone on the recording track. Leave Link at 0. Start with Adaptive LPC, Monitor set to Excitation and conservative output gain. Compare Original and Removed. This is an estimated residual and can retain some pitch.
2. Render the processed item or stem as WAV. Inspect the level before normalizing. Avoid rendering the downstream resonators into this sample.
3. Load the WAV into a pitch-bending sampler on an instrument track. Set its root note, loop and wheel range there. Insert BOAR after the sampler, choose **Excitation → External** and **Audition → Live resonators**. Keep MIDI control off on BOAR for a stationary body. If you want body tracking too, route MIDI to both and choose a separate wheel range in BOAR.

## Live pairing

Select the audio track and run **BOAR Link**. It inserts the extractor before the first top-level BOAR and its adjacent automation companion, or appends the pair when no bank exists. An adjacent extractor is reused. The action is undoable. For a manual setup choose the same nonzero Link on the extractor and **Drop destination and link** on BOAR. Choose A or B with the same number to change the map destination. No link is needed for the render workflow.

Audio travels through the normal FX chain. A link number carries settings, a heartbeat and the first eight slot frequencies. Each active pair needs its own number (1–16). The script checks top-level track and master FX across open projects. For containers, take FX or duplicated tracks, verify numbers manually. Linked status confirms activity, not the audio route. A bypassed or sleeping instance may disappear after a quarter second of processing.

Open **Excitation** beside Body with the audition grid closed. Allow about 820 × 360 pixels for the editor. When the companion connects, its settings populate the panel. **Pull** refreshes the panel from the companion. **Apply** sends the panel settings upstream. Use the companion's sliders for automation. Shared controls can take one block to propagate. A linked extractor processes the audio before External or Extract, so leave the bank on External to avoid a second pass if the link drops.

| Source | Use |
| --- | --- |
| External | Pass track input to the bank, including an upstream extractor or sampler. |
| Extract | With no companion, process track input internally. With an active link, accept upstream audio. |
| String | Silence track input and trigger the Body string. |
| Loop WAV | Drop a mono/stereo WAV onto the Excitation panel or choose Action → Load excitation WAV. |

The preview shows a rolling peak envelope. Wet 0% monitors the source, including a triggered string. Turn off Noise exciter and MIDI string when isolating a source. Loop WAV is a fixed-speed, mono audition loop, downmixed from up to 980,000 source frames and saved with the project. It restarts with transport playback. Use an external sampler for MIDI pitching and polyphony. Clear WAV removes only this loop.

### Extraction methods

- **Adaptive LPC** subtracts a 20-tap linear prediction. Detail sets adaptation speed. Try this first on singing or sustained pitched material.
- **Band whitening** balances nine broad frequency bands with bounded gain. Detail sets the amount of equalization.
- **Modal subtraction** rejects eight narrow bands. Standalone it uses harmonics of the root slider. Internal or linked it uses current frequencies in slots 1–8, with a block of control latency. It does not fit or invert the entire bank. Higher Detail makes narrower cuts.

Strength blends the residual with the input. Preserve attacks backs off processing on sharp onsets. Texture mixes original material back in. Match compensates excitation level by up to 4×. For a subtraction check disable Match and set trim to 0 dB. Excitation plus Removed then sums to Original.

## Try a plucked instrument

Load BOAR on a track with processing active. On a fresh instance the A demo works immediately. Exit Audition, choose **Body** beside Morph and click **Pluck**. For a starting patch set Modes to 8, Sharpness to 16, Wet to 55% and Rate to 0.05. Choose Bandpass on the Bank row and try another pluck. Keep the Audition slider on Live resonators. Map tones bypass the body.

The top row sets the bank. The second row assigns the selected numbered slot or restores Inherit. All slots use Modal on first load. Bank and slot settings save with the project. Importing A resets the slot overrides. Reset bank restores the shared controls and leaves overrides intact.

| Type | Response |
| --- | --- |
| Modal | Original rotating resonator with Q-controlled decay |
| Bandpass | Broader second-order filter using 15% of the effective Q |
| Comb | Direct excitation plus a fractional delay with feedback |
| Delay | Delayed signal only, with high-frequency damping inside the loop |
| Coupled | Modal slots exchange energy in pairs 1–2, 3–4 and so on when both use Coupled |

Delay feedback controls Comb and Delay. Slot feedback offset adds to their feedback up to 0.985. In the other types the offset scales Q, with +0.25 doubling it. Comb and Delay use up to 4094 samples per channel per slot. The lowest tuned frequency is about 11.7 Hz at 48 kHz or 23.5 Hz at 96 kHz. Large-jump tails and crossfades apply to Modal and Coupled. Switching type clears that slot’s stored energy.

**Pluck** triggers a monophonic Karplus–Strong string at the Pluck note setting. For keyboard input enable both MIDI string in Body and MIDI control on the MIDI performance page. Leave Note tracking at zero for a stationary body. Each note-on retriggers the string at the incoming pitch and velocity. It rings after release. Clear ringing and MIDI stops it. String level affects both dry and wet paths. String sustain controls loop gain. Damping affects the string and Delay. Exciter brightness and saturation shape the combined input before the resonators. Leave MIDI string off for an external synth alone.

The string uses an integer delay and a damping filter, so tuning is approximate. This is an experimental body and exciter model. Start with low monitoring levels and leave Wet soft clip enabled while exploring high feedback.

## Audition and narrow down 64 resonators

Select **Action → Vocal setup A** first if desired, then choose **Super resolution** under Play and import before dropping the recording. Vocal setup itself selects Vocal detail. Reanalyze older samples to populate additional tracks. Set Modes to 64 if upgrading.

Turn monitoring down and open **Audition**. Choose **Hear A** or **Hear B** above the grid. B appears after loading a second map. This temporarily isolates the chosen source at full wet, overriding morph automation and pinned blends. Map tones start automatically. Toggle to Live input to hear the filters driven by your track.

- Click one tile and press **Keep solo** to retain only that slot. For several, Shift-click tiles to mark them green and press **Keep marked**. Marks take precedence over solo.
- The grid closes gaps and keeps the original numbers. The count shows how many slots remain. Removed tracks disappear from Map and no longer contribute to that source during morphing. Keep leaves the global Modes setting unchanged. Set it to 64 to hear high-numbered slots outside Audition.
- **Restore all** brings back the original tracks on that side. Right-click mute and Unmute affect only retained tracks. **Clear marks** cancels a pending selection.
- Click **Audition** again before closing the FX window to resume the normal mix. Set Morph to 100% if you want B alone in normal playback, with modulation and pair overrides off.

A and B save separate selections, marks and mutes. They share a morph engine and paired slot controls. Loading a replacement map resets that side's selection. Old pair mutes are copied to both sides on upgrade. Unmute each side as needed. Global controls and the Body model remain shared.

**Super resolution** uses an 8192-point FFT, a roughly 85 ms Hann window at 44.1/48 kHz, interpolated peaks and approximately 2 ms steps up to 4096 frames. Longer clips increase the step. The longer window helps separate close tones but can blur rapid movement. Use Vocal detail for fast vibrato. Analysis runs one frame per audio block, so expect a wait. Two full maps add about 10 MiB of raw saved data.

Version 2 reads older 16-slot maps. Save a project copy before upgrading because older versions cannot read the expanded maps.

Upgrading? Back up your existing file and project, close REAPER, then replace the effect at its existing path. Existing slider numbers are retained. A preset recall now clears ringing voices, held MIDI controls and pending WAV analysis. **Action → Clear ringing and MIDI** resets filter memory and MIDI controls without removing maps. A long WAV now shows a warning when only the first segment was imported.

## Check what the analyzer heard
 
For overtone singing select Listen to map, set **Overtone solo** to Band only and listen for movement between 700 and 1700 Hz. Return to Full bank and raise **Overtone band** by 6–8 dB. The band has tapered edges and applies to both live and map tones. Vocal detail now admits peaks down to −60 dB relative to the frame maximum, subject to the absolute noise floor and 64-slot limit. Reanalyze to use the lower cutoff.

Set Wet to 100% under Levels and transitions. On **Play and import**, choose **Audition → Listen to map**. This generates centered sine tones from the current mode frequencies and strengths. It works with silent input while the host processes audio. Turn monitoring down first. This diagnostic plays continuously even when the cursor is frozen. Set Morph to 0% and disable modulation to inspect A alone. Right after loading a vocal, try Vocal setup A and a fresh analysis.

Return to **Live resonators** for synth-only excitation. If the low drone disappears, add a little noise or choose **Live plus map** to blend in the pitched tones. **Map tone level** sets their level before bank gain. **Low modes below 300 Hz** adjusts both paths and tapers to zero at 600 Hz. Try +6 dB. It cannot generate missing input frequencies in Live resonators.

## Drop a vocal and follow vibrato

On a fresh instance select **Action → Vocal setup A** before importing. It selects Vocal detail, A, full forward looping at 1×, 3 ms glide and zero dispersion, drift and automatic morphing. It disables the position sequence and sets global morph to A. It does not turn on noise or change existing MIDI and follower settings.

Close the Excitation tab and drag one WAV from the file manager onto the graphical editor below the sliders. **Drop destination** selects A or B. Only the first file is used. Dropping replaces that map after successful analysis, just like Analyze A/B. If the host does not accept drops, use the Data/BOAR method below. Import between takes. Reimport existing maps to change analysis resolution.

Start playback. For a diagnostic use Wet 100%, Noise exciter −36 dB and Q around 100. Bring the noise up slowly. A broadband exciter can reveal moving peaks that a steady synth harmonic misses. The vocal itself never plays. Use Map to inspect the source and Solo to audition one mode.

Vocal detail uses a roughly 45 ms Hann window at 44.1/48 kHz, zero padding, log-magnitude peak interpolation and approximately 5 ms steps up to 5.12 seconds. Longer clips increase the step to fit 1024 frames. The shorter window favors motion over separation of nearby peaks. Standard can be better for closely spaced low drones. All modes track up to 64 peaks. Native window drop handling still needs REAPER verification.

## Try a moving sound without WAVs

After installation, leave the demo on A. Choose **Action → Load B chimes**. This replaces B with a synthetic six-second inharmonic map. Play a bright, sustained synth through BOAR, or raise Noise exciter to −36 dB under **Controls → Levels and transitions**.

Choose **Controls → Morph**. Set Morph motion to **Sine**, period to **35 seconds**, depth to **100%** and Mode phase spread to **65%**. Each pair now moves between the two maps at a different point in the cycle. Try **Wander** for a less regular sound. The bright graph line under **Morph** is the editable Drawn path. The B percentage above the editor reports the selected pair's current blend.

## First sound

1. The **Controls** menu at the bottom of the sliders switches between Play and import, Resonators, Morph, Levels and transitions, Input response, MIDI performance, or All. Source and Action stay visible. Switching pages leaves processing and automation active. Put BOAR **after** a stereo synth. Start with the synth level low and hold a bright saw chord. The included eight-second demo map moves at 0.08×. For a stand-alone check, start playback and raise Noise exciter from off to −36 dB.
2. Try **Manual position** and sweep Position. Switch to **Free ping-pong**, Rate 0.04, Sharpness 140, Time dispersion 18%, Drift 6 cents. Try **Hold** while changing synth notes. Hold stops traversal while the filters continue receiving audio. Set Drift to zero for fixed frequencies.
3. Keep Wet at 100% to hear the bank alone. A sine wave may miss most of the modes. Add a little noise or brighten the synth. Narrow resonances can get loud when a harmonic lines up. Wet soft clipping starts enabled and applies only to the wet signal.

## Analyze a recording

Copy a mono or stereo WAV into **Data/BOAR** before loading the FX. Reopen the instance if the file list needs refreshing. Select **Source WAV**, then **Action → Analyze A**. Let REAPER process audio until the display shows A. The action returns to Idle automatically. File reading is synchronous, so import between takes. Analysis advances one frame per audio block.

Analyzing A replaces A and resets shared mode controls, overrides and pairings. Analyzing B replaces only B and its drawn curves. Save a preset first to keep them. The project stores the analyzed map, mode controls, drawn curves and sequence. **Restore A demo** replaces the map.

BOAR analyzes the first 20.48 seconds, capped at 3,801,088 interleaved samples (2,812,480 while an excitation WAV is loaded). It averages stereo channels, so out-of-phase material can cancel. Use 44.1 or 48 kHz for best bass resolution. A 4096-point Hann FFT every 20 ms finds up to 64 peaks and first predicts continuing frequency motion from the two previous frames, then checks nearby peaks and assigns remaining slots. Stronger peaks get first choice within each pass. Tracks can swap at crossings or be reused after a peak disappears. Q is a synthesis setting. The analyzer does not estimate physical damping.

## Perform with MIDI

Select **Controls → MIDI performance**, enable MIDI control and choose a channel. BOAR needs the synth audio and the original MIDI. If your instrument consumes MIDI, put the MIDI item on a separate track and send MIDI to both the instrument and BOAR tracks. Send the instrument audio to BOAR with MIDI disabled on that audio send to avoid duplicates. Disable the instrument track’s master send for wet-only monitoring.

- **Scrub a recorded gesture** with Transport set to Manual position, Position 50%, Pitch wheel range 0 and Wheel to position +50%. The wheel now covers the entire loop region. Center returns to its midpoint.
- **Follow a melody** with Note tracking 100%. Reference note 60 leaves the bank unchanged. Note 72 moves it up an octave. This is relative transposition of the entire bank. The most recent held note wins, releasing it restores the previous held note, and releasing all notes removes note tracking. Pitch bend remains active independently. Match the range to the incoming performance, for example 24 semitones for a ±24 Vocal Expression export.
- **Blend maps** with Morph A to B at zero, Morph motion Off, Controller number 1 and CC to morph +100%. CC11 works too. CC can also shift position and multiply Q by powers of two. Wheel to morph is bipolar. Pinned pairs retain their overrides.
- Motion, input response and MIDI offsets add together. Manual position and morph clamp at their limits. Loop positions wrap. Hold pauses automatic traversal while live MIDI still responds.

MIDI control defaults to Off. BOAR forwards MIDI with its original timing. Changes take effect at event offsets with the usual glide and gain smoothing. CC120 and CC123 clear held notes and controller offsets. CC121 resets wheel and CC offsets. Sustain pedal messages pass through without latching notes in BOAR. More than 4096 matching note, CC or bend events in a single block resets control state for that block.

## Play the resonances with synth dynamics

Start with the demo A and **Action → Load B chimes**. Set Morph motion to Off and Morph A to B to 0%. Under **Controls → Input response**, switch Input follower On and set Morph response to +100%. Play a quiet chord and slowly open the synth volume. The orange bar above the mode buttons shows the control signal. If it stays full, raise Floor or Range. If it barely moves, lower Floor.

The detector takes the louder absolute sample across left and right before input drive and internal noise. Attack and Release smooth its peaks. At the defaults, −54 dBFS gives no response, −33 dBFS gives half, and −12 dBFS gives full response. These are smoothed peak levels. Release is a time constant, so the meter can take several release intervals to settle.

- **Position response** adds a percentage of the loop span. Try Manual position at 5% with +85% response. Loop modes wrap at the end.
- **Morph response** adds percentage points after automatic movement. Pinned pairs stay pinned. For reverse motion, start at 100% B and set −100% response.
- **Pitch response** adds semitones. **Q response** scales sharpness by powers of two. Try +1 for twice the Q at full input.
- **Hold** locks the response while the detector keeps tracking. Switching the follower off removes all four offsets. Saved presets retain settings and start tracking the current input on playback.

## Morph between two sounds

Try a sustained chord through a bell and a bowed string. Set **Action → Analyze A** on the bell. After it finishes, select the string WAV and choose **Analyze B**. You can also leave the built-in demo on A and load only B.

1. Set **Morph A to B** to 0%, then slowly automate it to 100%. Each matched pair moves in pitch along a logarithmic scale. Halfway between 110 and 440 Hz is 220 Hz. Strengths blend linearly before bank normalization. A mode present on only one side fades at its own pitch.
2. **Follow A** samples both maps at the same percentage, even with different durations. A sets the traversal time. Try **Independent** and set B to a fixed position while A moves, or automate B position separately.
3. The top row selects an A slot. The bottom B row shows its partner. Click a different B number to swap the two assignments. Solo the A slot while choosing a partner by ear. **Reset pairing** restores numerical order.
4. Drag the percentage bar beside **Follow** to pin the selected pair to a specific morph amount. Click **Follow** to return that pair to global automation. Try keeping the bass on A while the upper modes move toward B.
5. **Edit A** and **Edit B** select the source for Map, Pitch, Gain and Q. Each map keeps its own curves. The five controls above the graph affect the pair together. Reset clears those controls, the local morph override and the selected side's curves. **Remove B** returns to A alone.

Both maps are saved in the project. Loading a 0.4 state starts with B empty. The new motion lane defaults to a triangle on older states. Save a separate copy before upgrading if you need to return to 0.4.

## Animate the morph

Both maps must be loaded. Under **Controls → Morph**, choose a motion source.

| Motion | Behavior |
| --- | --- |
| Off | Use the Morph A to B slider directly. |
| Sine | Move from A to B and back once per period. |
| Wander | Move smoothly between deterministic random targets. The period sets the time between targets. |
| Drawn | Click the Morph tab and draw one cycle. Bottom is A and top is B. Right-click restores a triangle. Match the ends for a smooth loop. |

**Motion depth** blends from the manual slider value at 0% to the full motion at 100%. A pinned pair ignores motion until you click Follow. **Mode phase spread** offsets each pair's clock. This is independent of Time dispersion, which changes where each pair reads its sample.

**Free** runs while BOAR processes audio. **Project** follows project seconds relative to Project anchor, including after seeking. Freeze holds automatic morph phase as well as map traversal. Releasing it in Project mode rejoins the current project time. The position Sequence and Morph curve have separate periods. Try 16 and 37 seconds for slowly changing combinations.

## Edit the sound

- **Map** shows original frequency tracks on a log scale. Click a line or one of the 64 numbered slots across four pages. The orange line follows the selected slot on the displayed source.
- Drag the five horizontal controls for level, rate multiplier, cycle offset, Q multiplier and transposition. Right-click a control for its default. Try Rate × −1 for contrary motion or 0 for a fixed slot. The global Modes setting enables the first N slots.
- **Pitch**, **Gain** and **Q** let you draw per-slot offsets across sample time. Center is neutral. In Offset st mode, Pitch spans ±24 semitones, gain ±24 dB, Q ±4 octaves. Blue shows the source level. Right-click the graph to clear that curve. Reset clears all edits for the selected slot.
- **Relative** normalizes the active weight vector before individual gain edits. **Absolute** retains the source envelope relative to the loudest peak. **Uniform** equalizes present peaks. Contrast exaggerates differences above 1. Spread expands frequency spacing around 440 Hz.
- **Crossfade** under Large jumps feeds the outgoing and incoming filters from the live exciter and fades between them over 5–3000 ms. Further jumps during the fade retarget the incoming filter. One extra voice per mode bounds CPU use. Try 250 ms for abrupt map changes.
- **Leave ringing tails** lets the previous filter decay on frequency jumps above roughly 1.7 semitones. Each slot keeps one outgoing voice. A later jump can replace it. Glide smooths the active frequency and Q.

## Arrange movement

Position is relative to the loop region. Keep Loop end above Loop start. Manual position reads the slider directly plus mode offsets. Free modes restart with playback. Project loop derives phase from project seconds, anchor and current rate. Changing rate in this mode can jump position. Use free modes for continuous rate changes.

For repeatable movements, click **Sequence**, draw a position curve and enable **Project sequence**. The bottom is loop start and the top wraps to loop start. The 257-point curve repeats every Sequence length seconds relative to Project anchor, including before the anchor. It overrides transport and global rate. Set Position to zero for direct mapping. Right-click to restore a ramp. Per-mode rate scales this phase. Use REAPER envelopes for global controls. Seeking restores project phase, while filter history and drift depend on previous audio processing.

## Verification

Tested in ysfx. The output test measures pitch, decay, channel separation and clearing at 44.1, 48 and 96 kHz. The full smoke suite runs at 48 kHz. Native REAPER window layout, mouse handling, preset recall and real-time performance still need in-host validation. The editor is designed for at least 820 pixels of width. Resize the FX window to expose the graph below the sliders.

To run the smoke tests in a fresh checkout with a built ysfx static library, set YSFX to its source directory. Use a disposable working directory because the fixture generator writes Data/BOAR/test.wav.

```sh
g++ -I"$YSFX/include" tests/smoke.cpp "$YSFX/build/libysfx.a" -lpthread -o smoke
python3 tests/fixture.py && ./smoke
g++ -I"$YSFX/include" tests/extraction.cpp "$YSFX/build/libysfx.a" -lpthread -o extraction && ./extraction
python3 tests/fixture.py sweep && ./smoke sweep
g++ -I"$YSFX/include" tests/vibrato.cpp "$YSFX/build/libysfx.a" -lpthread -o vibrato
python3 tests/fixture.py vibrato && ./vibrato
python3 tests/bank_fixture.py
g++ -I"$YSFX/include" tests/bank.cpp "$YSFX/build/libysfx.a" -lpthread -o banktest && ./banktest
python3 tests/editor.py
g++ -I"$YSFX/include" tests/tuning.cpp "$YSFX/build/libysfx.a" -lpthread -o tuning && ./tuning
g++ -I"$YSFX/include" tests/body.cpp "$YSFX/build/libysfx.a" -lpthread -o bodytest && ./bodytest
g++ -I"$YSFX/include" tests/audio.cpp "$YSFX/build/libysfx.a" -lpthread -o audio
./audio
```

Additional checks cover page visibility, built-in chimes, motion phase, freeze, crossfade completion and short blocks. The fixtures cover a 48 kHz mono tone and a 44.1 kHz stereo sweep. Checks include movement, hold, project sync, the default sequence, analysis, both morph endpoints, the logarithmic midpoint, two-map state recall, dry routing and finite output.
