# BOAR · Bank Of Automated Resonators

**Version 3.0.0 for REAPER** · Turn a recording into a moving set of resonances, then play them with a synth, a guitar, noise or BOAR’s built-in string. Banks A and B each have 64 resonators. They process the same input independently, so you can crossfade between them without sliding one pitch into another.

[Download ZIP](https://github.com/downfall318/BOAR/archive/refs/heads/main.zip) · [Install](#installation) · [First sound](#first-sound) · [Hear both banks](#hear-both-banks) · [Import a WAV](#import-a-wav) · [Automation](#automation-setup) · [Troubleshooting](#troubleshooting)

## Installation

Use a current version of REAPER with [256-parameter JSFX support](https://www.reaper.fm/sdk/js/js.php) for all automation lanes. BOAR runs inside REAPER. You can try it with no additional plugins, scripts, samples or Python.

1. [Download the main branch ZIP](https://github.com/downfall318/BOAR/archive/refs/heads/main.zip) and extract it. Open the extracted **BOAR-main** folder.
2. In the REAPER installation you use, choose **Options → Show REAPER resource path in explorer/finder**. Keep that folder open. This also locates the correct folder for a portable installation.
3. Inside that resource folder, open **Effects** and create a folder named **BOAR**. Copy **BOAR.jsfx** and the entire **shared** folder into it. Keep the file names and extensions intact.
4. Check the two paths below. Both start at the REAPER resource folder.

| Required path | Purpose |
| --- | --- |
| `Effects/BOAR/BOAR.jsfx` | Main effect, editor and built-in demos |
| `Effects/BOAR/shared/excitation.jsfx-inc` | DSP code imported by the main effect and extractor |

**Finish setup**

1. Restart REAPER. Open a track’s **FX** window, choose **Add**, search for **BOAR** and insert **JS: BOAR - Bank Of Automated Resonators**. The shared file loads automatically.
2. Follow [First sound](#first-sound) before adding any optional tools.

### Optional files

Copy only what you plan to use. All paths are relative to the same REAPER resource folder.

| To do this | Copy or create |
| --- | --- |
| Automate pitch and strength separately for A and B | `Effects/BOAR/BOAR Automation.jsfx` |
| Extract excitation upstream or render a residual WAV | `Effects/BOAR/BOAR Excitation Extractor.jsfx` |
| Insert and pair the extractor automatically | `Scripts/BOAR Link.lua` |
| Add sine, square or triangle shapes to automation points | `Scripts/BOAR Wave Menu.lua` |
| Choose recordings from the **Source WAV** dropdown | Create `Data/BOAR/` and put mono or stereo WAVs there. Drag-and-drop also works without this folder. |

For each Lua script, open **Actions → Show action list**, choose the **Main** section, then **New action → Load ReaScript** and select the copied file. Run it from the Actions list or assign a shortcut. The **Wave Menu** works with a selected envelope without SWS. SWS adds mouse targeting.

### FX order

Read each row from left to right on one track. For an audio item, the item itself supplies the input. For a virtual instrument, insert the instrument first.

| Setup | Signal path |
| --- | --- |
| Basic | Instrument or audio → BOAR |
| Per-bank automation | Instrument or audio → BOAR Automation → BOAR |
| Linked extraction | Instrument or audio → BOAR Excitation Extractor → BOAR |
| All optional effects | Instrument or audio → BOAR Excitation Extractor → BOAR Automation → BOAR |

Keep **BOAR Automation** immediately before the bank with MIDI passing between them. The Lua actions run from REAPER’s Actions list. **BOAR Link** pairs the extractor with the bank. Install the automation effect separately if you need it.

### Upgrade an existing installation

Save a project copy and back up the old files. Close REAPER and replace files **in their existing locations** so projects keep finding the same effect. Update the shared folder and any optional tools from the same ZIP. Component version comments can differ. Avoid leaving a second copy in another Effects folder.

- **Moving from Morph to Crossfade** — Existing slider 28 envelopes now fade independent audio outputs. A project that used Morph for pitch glides will sound different. Keep the old installation available if you need the original sound.
- **Controls** — All has been removed. Check saved page choices and page automation. Input response is now 4 and MIDI performance is 5.
- **Dry level** — Older projects may recall zero on slider 63. Set Dry to −1 for the original inverse Wet behavior.
- **Older 16-slot maps** — Set Modes to 64 and reanalyze the original WAV to populate additional slots. Save a copy before replacing a map.

## First sound

New instances start with both banks empty. Drop a WAV on the editor or open **Tuning → New manual A** to build a bank. Saved projects retain their maps. For this demo, use a fresh instance on an empty track. Lower your monitor level, start playback and leave **Audition** above the grid off.

1. In **Controls → Play and import**, choose **Action → Restore A demo** and leave the **Audition** dropdown on **Live resonators**.
2. In the graphical editor below the sliders, click **Body → Pluck**. You should hear a short ringing sound through the built-in A map. Resize the editor to at least 820 × 380 pixels if the buttons are cut off.
3. For continuous sound, choose **Controls → Levels and transitions**. Set **Dry** to 0%, **Wet** to 100% and slowly raise **Noise exciter** from its minimum to −36 dB. Turn noise back down to its minimum when you switch to an external instrument.

Click the red **MUTE ALL** button at the top left, or select **Action → MUTE ALL**. This silences both outputs, including dry audio, clears ringing and held MIDI state, and stops the internal sources. Click **RESUME** to fade back in over 10 ms. Continuous sources can sound again immediately on resume. This is a temporary local mute. Other tracks, MIDI thru and downstream effects continue.

## Hear both banks

Keep the noise running from the previous step. Choose **Action → Load B chimes**. This replaces B, so save any existing B map first.

1. Close the **Audition** grid. You should see **Edit A** and **Edit B**. These select what you change. Either selection lets you hear the mix.
2. Choose **Controls → Crossfade** and set **Crossfade motion** to **Off**.
3. Sweep **Crossfade A to B** from 0% (A demo) to 100% (B chimes). Return to **50%** to hear both at about −3 dB each. Both banks continue ringing even at the silent end of the fade.

| Control | What you hear |
| --- | --- |
| **Edit A / Edit B** | The normal mix. Switching editors also clears a slot solo. |
| **Audition** button → **Hear A / Hear B** | One bank at full wet. Choose **Wet** for the actual resonators or **Sine** for reference tones. Click **Audition** again to leave. |
| **Play and import → Audition** dropdown | Outside the grid, **Live resonators** uses the exciter, **Listen to map** generates tones, and **Live plus map** combines them. |
| **Levels and transitions → Large jumps → Crossfade** | Smooths sudden pitch changes within a slot. The A/B mix has its own control. |

On an existing patch, check **Follow** for pinned pairs, MIDI, input response and track envelopes if the slider does not give the expected mix. Correlated banks can add about 3 dB at the midpoint. Leave headroom. Processing two full banks can roughly double resonator CPU use.

## Import a WAV

**A map supplies changing frequencies and strengths. An exciter supplies the audio.** To hear the original recording through the bank, play it on the track or use **Excitation → Loop WAV**.

1. Save the current patch. Close the Audition grid and select **Map** in the editor.
2. In **Controls → Play and import**, choose **Analysis for next import** and **Drop destination and link**. Choose **A** or **B** for an unlinked bank. If linked, keep the same link number when switching sides.
3. Drag one WAV from your file manager onto the graphical editor below the sliders. Dropping on the **Excitation** panel instead loads an audio loop.
4. Leave audio processing active while analysis finishes. **Action** returns to Idle before analysis is necessarily complete. Set **Crossfade A to B** to the bank you loaded and play an input or click **Body → Pluck**.

**Menu alternative.** Copy a mono or stereo WAV into **Data/BOAR** before loading the FX. Reopen the instance if the file list needs refreshing. Select **Source WAV**, then **Action → Analyze A** or **Analyze B**. Let REAPER process audio until analysis finishes. The action returns to Idle automatically. File reading is synchronous, so import between takes. Analysis advances one frame per audio block.

Analyzing A replaces A and resets shared mode controls, overrides and pairings. Analyzing B replaces only B and its drawn curves. Save a preset first to keep them. The project stores the analyzed map, mode controls, drawn curves and sequence. **Restore A demo** replaces the map.

### Analysis settings

BOAR analyzes the first 20.48 seconds, capped at 3,801,088 interleaved samples (2,812,480 while an excitation WAV is loaded). It averages stereo channels, so out-of-phase material can cancel. Use 44.1 or 48 kHz for best bass resolution. In Standard mode, a 4096-point Hann FFT every 20 ms finds up to 64 peaks and first predicts continuing frequency motion from the two previous frames, then checks nearby peaks and assigns remaining slots. Stronger peaks get first choice within each pass. Tracks can swap at crossings or be reused after a peak disappears. Q is a synthesis setting. The analyzer does not estimate physical damping.

**Super resolution** uses an 8192-point FFT, a roughly 85 ms Hann window at 44.1/48 kHz, interpolated peaks and approximately 2 ms steps up to 4096 frames. Longer clips increase the step. The longer window helps separate close tones but can blur rapid movement. Analysis runs one frame per audio block, so expect a wait. Two full maps add about 10 MiB of raw saved data.

## Mix and sample dynamics

Under **Levels and transitions**, set **Dry** and **Wet** independently from 0 to 100%. Negative Dry (default −1) follows 100% minus Wet for the original crossfade. Check Dry when reopening older projects because some may recall reserved parameter 63 as zero. Audition bypasses both levels for full wet monitoring.

Analysis already measures each peak over time. Choose **Resonators → Balance → Absolute** and **Strength contrast 1** to follow those amplitudes relative to the strongest peak in each map. This measures spectral level, including the original excitation. It cannot isolate the physical gain of a resonator from a single recording.

## Troubleshooting

| Symptom | What to check |
| --- | --- |
| BOAR is missing from Add FX | Check the active resource path, extract the ZIP, verify the required paths above and restart REAPER. Clear FX browser filters and search all JS effects. |
| Error opening the shared import | The `shared` folder must sit beside `BOAR.jsfx` and contain `excitation.jsfx-inc`. Check for a hidden extra `.txt` extension. |
| The FX window has no bank editor | Select the main bank in the FX chain. Automation exposes envelope parameters. The extractor has its own sliders. |
| Source WAV is empty | Put WAVs in the resource folder’s `Data/BOAR`, separate from `Effects/BOAR`. Try a fresh instance or drop a WAV on Map. |
| Sine works but Wet is silent | Start playback and try Pluck or Noise exciter. Check Wet, the selected bank, slot mutes, solo and the red RESUME button. A narrow input can miss the resonances. |
| Only one bank is audible | Load B, exit the Audition grid and try the [two-bank check](#hear-both-banks). **Mute bank** persists after the grid closes. Use **Unmute** on the affected side. |
| Automation has no effect | Check FX order and MIDI routing. Choose a lane under BOAR Automation for the audible bank and match its units to the bottom Tuning row. |
| The wave action cannot find a target | Select one BOAR Automation pitch or strength envelope and at least two points on it. A project time selection alone is insufficient. |

## Reference

[Audition](#audition-and-narrow-down-64-resonators) · [Tuning](#tune-individual-resonators) · [Wave Menu](#add-waves-to-an-existing-envelope) · [Live pairing](#live-pairing) · [MIDI](#perform-with-midi) · [Verification](#verification)

## Audition and narrow down 64 resonators

Select **Action → Super setup A** first if desired, then choose **Super resolution** under Play and import before dropping the recording. Reanalyze older samples to populate additional tracks. Set Modes to 64 if upgrading.

Turn monitoring down and open **Audition**. Choose **Hear A** or **Hear B** above the grid. B appears after loading a second map. This temporarily isolates the chosen source at full wet, overriding crossfade automation and pinned blends. **Wet** starts automatically and plays the actual resonators. Supply track audio, a loop, a pluck or noise. **Sine** plays reference tones even without input. **Mute bank** silences all slots in the selected bank and ends solo. Right-click tiles to enable any combination or press **Unmute**. These mutes persist after leaving Audition and do not remove tracks or clear marks.

- Click one tile and press **Keep solo** to retain only that slot. For several, Shift-click tiles to mark them green and press **Keep marked**. Marks take precedence over solo.
- The grid closes gaps and keeps the original numbers. The count shows how many slots remain. Removed tracks disappear from Map and no longer contribute to that source during crossfading. Keep leaves the global Modes setting unchanged. Set it to 64 to hear high-numbered slots outside Audition.
- **Restore all** brings back the original tracks on that side. Right-click mute and Unmute affect only retained tracks. **Clear marks** cancels a pending selection.
- Click **Audition** again before closing the FX window to resume the normal mix. Set Crossfade to 100% if you want B alone in normal playback, with modulation and pair overrides off.

A and B save separate selections, marks and mutes. They share a crossfade engine and paired slot controls. Loading a replacement map resets that side's selection. Old pair mutes are copied to both sides on upgrade. Unmute each side as needed. Global controls and the Body model remain shared.

## Check what the analyzer heard


Set Wet to 100% under Levels and transitions. On **Play and import**, choose **Audition → Listen to map**. This generates centered sine tones from the current mode frequencies and strengths. It works with silent input while the host processes audio. Turn monitoring down first. This diagnostic plays continuously even when the cursor is frozen. Set Crossfade to 0% and disable modulation to inspect A alone.

Return to **Live resonators** for synth-only excitation. If the low drone disappears, add a little noise or choose **Live plus map** to blend in the pitched tones. **Map tone level** sets their level before bank gain. **Low modes below 300 Hz** adjusts both paths and tapers to zero at 600 Hz. Try +6 dB. It cannot generate missing input frequencies in Live resonators.

## Drop a vocal and follow vibrato

On a fresh instance select **Action → Super setup A** before importing. It selects Super resolution, A, full forward looping at 1×, 3 ms glide and zero dispersion, drift and automatic crossfading. It disables the position sequence and sets global crossfade to A. It does not turn on noise or change existing MIDI and follower settings.

Close the Excitation tab and drag one WAV from the file manager onto the graphical editor below the sliders. **Drop destination and link** selects A or B. Only the first file is used. Dropping replaces that map after successful analysis, just like Analyze A/B. If the host does not accept drops, use the [Source WAV method](#import-a-wav). Import between takes. Reimport existing maps to change analysis resolution.

Start playback. For a diagnostic use Wet 100%, Noise exciter −36 dB and Q around 100. Bring the noise up slowly. A broadband exciter can reveal moving peaks that a steady synth harmonic misses. The vocal itself never plays. Use Map to inspect the source and Solo to audition one mode.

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

## Crossfade between two sounds

Try a sustained chord through a bell and a bowed string. Set **Action → Analyze A** on the bell. After it finishes, select the string WAV and choose **Analyze B**. You can also choose **Action → Restore A demo** and load only B.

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

## Try a plucked instrument

Load BOAR on a track with processing active. Choose **Action → Restore A demo** on a fresh instance. Exit Audition, choose **Body** beside Fade and click **Pluck**. For a starting patch set Modes to 8, Sharpness to 16, Wet to 55% and Rate to 0.05. Choose Bandpass on the Bank row and try another pluck. Keep the Audition slider on Live resonators. Map tones bypass the body.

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

## Play without a recording

1. Send an exciter synth into **BOAR Automation → BOAR**. For fixed tuning alone you can omit Automation.
2. Close Audition and open **Tuning**. Click **New manual A** twice within four seconds. This replaces A's map, tuning, automation modes and selection flags. **New manual B** does the same for B. Save a copy first if you need the previous map. Existing REAPER items and shared pair settings stay in place.
3. Each fresh bank has 64 sustained modes at 110, 220, 330 Hz and successive harmonics, with progressively softer levels. Each is independently tunable. Start with **Modes** at 1 to hear the first by itself. Set Crossfade to 0% for A or 100% for B. Select **Edit A** or **Edit B**, choose the slot and adjust its Absolute target. Feed in audio to make it ring.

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

## Audition a Trim value

1. With audio processing running, open **Audition**, select a tile and click **Try 01** (the number follows the shared pair). This solos the wet resonator in the bank you hear. With silent input, Try and each value change send a short noise burst through the filter. Incoming audio or the built-in exciter cuts the burst short. Try temporarily bypasses the slot mute and supplies missing pitch (110 Hz × bank slot number) or silent amplitude. Stop restores the map and mute behavior. Drag Pitch, Strength or Q. Right-click a bar to center it or click **Neutral** for all three.
2. Read **Point** below each bar, or click the field and type a normalized value from 0 to 1 with up to six decimal places. Enter applies it to the preview. Backspace removes a digit and Esc cancels. No script or extension is required.
3. In Trim/Read, open the matching **BOAR 01 Pitch**, **BOAR 01 Strength** or **BOAR 01 Q** envelope on the main effect. Edit a point and type the displayed number into its value field. Repeat for each change you want to keep.
4. Click **Stop** to hear the envelopes again. End solo and close Audition for the mix. Preview never writes automation. Keep the editor open while trying settings.

The three controls temporarily replace the shared pair's envelope values, starting from their current settings. Both paired voices receive these values in normal playback, even if B is remapped. Use the number on Try. The companion's A/B envelopes have different targets. A value of 0.5 is neutral. Pitch spans ±24 semitones, Strength ±24 dB and Q ×1/16 to ×16. Live map movement, source automation and filter limits still matter. For example, 0.75 on Pitch doubles the current frequency, including a frequency set by absolute automation.

## Automation setup

BOAR itself accepts global automation and has hidden shared Pitch, Strength and Q parameters per pair. The companion controls A and B independently before crossfading.

Use a REAPER build supporting 256 JSFX parameters. Put BOAR Automation directly above BOAR in the same track's serial FX chain, after any excitation extractor. Each source has 64 slots with independent Pitch and Strength controls.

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

Select the audio track and run **BOAR Link**. It inserts the extractor before the first top-level BOAR and its adjacent automation companion, or appends the pair when no bank exists. An adjacent extractor is reused. The action is undoable. For a manual setup choose the same nonzero Link on the extractor and **Drop destination and link** on BOAR. Choose A or B with the same number to change the map destination. No link is needed for the render workflow.

Audio travels through the normal FX chain. A link number carries settings, a heartbeat and the first eight slot frequencies. Each active pair needs its own number (1–16). The script checks top-level track and master FX across open projects. For containers, take FX or duplicated tracks, verify numbers manually. Linked status confirms activity. Check audio routing separately. A bypassed or sleeping instance may disappear after a quarter second of processing.

Open **Excitation** beside Body with the audition grid closed. Allow about 820 × 360 pixels for the editor. When the companion connects, its settings populate the panel. **Pull** refreshes the panel from the companion. **Apply** sends the panel settings upstream. Use the companion's sliders for automation. Shared controls can take one block to propagate. A linked extractor processes the audio before External or Extract, so leave the bank on External to avoid a second pass if the link drops.

| Source | Use |
| --- | --- |
| External | Pass track input to the bank, including an upstream extractor or sampler. |
| Extract | With no companion, process track input internally. With an active link, accept upstream audio. |
| String | Silence track input and trigger the Body string. |
| Loop WAV | Drop a mono/stereo WAV onto the Excitation panel or choose Action → Load excitation WAV. |

The preview shows a rolling peak envelope. Dry 100% and Wet 0% monitor the source, including a triggered string. Turn off Noise exciter and MIDI string when isolating a source. Loop WAV is a fixed-speed, mono audition loop, downmixed from up to 980,000 source frames and saved with the project. It restarts with transport playback. Use an external sampler for MIDI pitching and polyphony. Clear WAV removes only this loop.

### Extraction methods

- **Adaptive LPC** subtracts a 20-tap linear prediction. Detail sets adaptation speed. Try this first on singing or sustained pitched material.
- **Band whitening** balances nine broad frequency bands with bounded gain. Detail sets the amount of equalization.
- **Modal subtraction** rejects eight narrow bands. Standalone it uses harmonics of the root slider. Internal or linked it uses current frequencies in slots 1–8, with a block of control latency. Each slot follows A through the midpoint and B above 50%. It does not fit or invert the entire bank. Higher Detail makes narrower cuts.

Strength blends the residual with the input. Preserve attacks backs off processing on sharp onsets. Texture mixes original material back in. Match compensates excitation level by up to 4×. For a subtraction check disable Match and set trim to 0 dB. Excitation plus Removed then sums to Original.

## Render one excitation and play it through a sampler

1. Put **BOAR Excitation Extractor** alone on the recording track. Leave Link at 0. Start with Adaptive LPC, Monitor set to Excitation and conservative output gain. Compare Original and Removed. This is an estimated residual and can retain some pitch.
2. Render the processed item or stem as WAV. Inspect the level before normalizing. Avoid rendering the downstream resonators into this sample.
3. Load the WAV into a pitch-bending sampler on an instrument track. Set its root note, loop and wheel range there. Insert BOAR after the sampler, choose **Excitation → External** and **Audition → Live resonators**. Keep MIDI control off on BOAR for a stationary body. If you want body tracking too, route MIDI to both and choose a separate wheel range in BOAR.

## Perform with MIDI

Select **Controls → MIDI performance**, enable MIDI control and choose a channel. BOAR needs the synth audio and the original MIDI. If your instrument consumes MIDI, put the MIDI item on a separate track and send MIDI to both the instrument and BOAR tracks. Send the instrument audio to BOAR with MIDI disabled on that audio send to avoid duplicates. Disable the instrument track’s master send for wet-only monitoring.

- **Scrub a recorded gesture** with Transport set to Manual position, Position 50%, Pitch wheel range 0 and Wheel to position +50%. The wheel now covers the entire loop region. Center returns to its midpoint.
- **Follow a melody** with Note tracking 100%. Reference note 60 leaves the bank unchanged. Note 72 moves it up an octave. This is relative transposition of the entire bank. The most recent held note wins, releasing it restores the previous held note, and releasing all notes removes note tracking. Pitch bend remains active independently. Match the range to the incoming performance, for example 24 semitones for a ±24 Vocal Expression export.
- **Blend maps** with Crossfade A to B at zero, Crossfade motion Off, Controller number 1 and CC to crossfade +100%. CC11 works too. CC can also shift position and multiply Q by powers of two. Wheel to crossfade is bipolar. Pinned pairs retain their overrides.
- Motion, input response and MIDI offsets add together. Manual position and crossfade clamp at their limits. Loop positions wrap. Hold pauses automatic traversal while live MIDI still responds.

MIDI control defaults to Off. BOAR forwards MIDI with its original timing. Changes take effect at event offsets with the usual glide and gain smoothing. CC120 and CC123 clear held notes and controller offsets. CC121 resets wheel and CC offsets. Sustain pedal messages pass through without latching notes in BOAR. More than 4096 matching note, CC or bend events in a single block resets control state for that block.

## Play the resonances with synth dynamics

Start with the demo A and **Action → Load B chimes**. Set Crossfade motion to Off and Crossfade A to B to 0%. Under **Controls → Input response**, switch Input follower On and set Crossfade response to +100%. Play a quiet chord and slowly open the synth volume. The orange bar above the mode buttons shows the control signal. If it stays full, raise Floor or Range. If it barely moves, lower Floor.

The detector takes the louder absolute sample across left and right before input drive and internal noise. Attack and Release smooth its peaks. At the defaults, −54 dBFS gives no response, −33 dBFS gives half, and −12 dBFS gives full response. These are smoothed peak levels. Release is a time constant, so the meter can take several release intervals to settle.

- **Position response** adds a percentage of the loop span. Try Manual position at 5% with +85% response. Loop modes wrap at the end.
- **Crossfade response** adds percentage points after automatic movement. Pinned pairs stay pinned. For reverse motion, start at 100% B and set −100% response.
- **Pitch response** adds semitones. **Q response** scales sharpness by powers of two. Try +1 for twice the Q at full input.
- **Hold** locks the response while the detector keeps tracking. Switching the follower off removes all four offsets. Saved presets retain settings and start tracking the current input on playback.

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

Additional checks cover page visibility, built-in chimes, motion phase, freeze, crossfade completion and short blocks. The fixtures cover a 48 kHz mono tone and a 44.1 kHz stereo sweep. Checks include movement, hold, project sync, the default sequence, analysis, both crossfade endpoints, the equal-power midpoint and hidden bank tails, two-map state recall, dry routing and finite output.
