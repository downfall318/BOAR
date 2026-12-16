# FFT branch verification

The primary effect is `BOAR + Strex.jsfx`. Keep the shared excitation include beside it. The candidate uses the same extractor link numbering and per-bank automation packet format as the previous BOAR.

## Candidate regression tests

From the repository root with a static ysfx build:

```sh
build_test() { g++ -std=c++17 -I"$YSFX/include" "tests/$1.cpp" "$YSFX/build/libysfx.a" -lpthread -ldl -o "/tmp/$1"; }
for t in pads pads_ui matrix try automation extraction fft; do build_test "$t"; done
/tmp/pads
python tests/pads_ui.py /tmp/pads_ui
python tests/pads_ui.py /tmp/matrix
python tests/try.py /tmp/try
/tmp/automation
python tests/fixture.py
/tmp/extraction
python tests/fft_fixture.py
/tmp/fft
python tests/pole_reference.py
python tests/dual_pole_reference.py
python tests/body_reference.py
python tests/response_reference.py
python tests/body_motion_reference.py
python tests/pole_motion_reference.py
python tests/coupling_reference.py
python tests/reconstruction_reference.py
lua tests/add_envelope.lua
```

The FFT regression imports an anti-phase stereo recording of two exponentially decaying modes (150 Hz, Q≈59; 700 Hz, Q≈122). It checks recovered frequency/Q, decay envelope, A/B independence, saved state and each analysis mode. The old bank and vibrato tests assert the obsolete frame interval and Super Resolution setting and are not part of the FFT suite. The remaining adapted tests use manually created banks rather than the removed factory demos. The UI tests copy the shared include into their temporary directory. The FFT test and updated suite have not been executed against a running REAPER or compiled ysfx host; execute the commands above before release.

## Historical tests

The previous BOAR-specific tests (absolute, audio, body, keep, lanes, live_try, mute, points, smoke, tuning and the editor/lanes Python drivers) are preserved for reference, with their old UI coordinates and demo fixtures. Run those against the original implementation on `main`, not against the candidate's changed interface. No old effect implementation is shipped in candidate.

## REAPER smoke checks

1. Install the candidate effect and shared include. Play MIDI with Strex direct enabled, then disable MIDI play. Check that audio processing still works independently.
2. Run BOAR + Strex Files.lua from Actions. Pick a WAV, analyze A/B, save/load a Pads file. Confirm another instance can load the file.
3. Run BOAR Link on a track. Verify extractor status and unique nonzero link; change extractor settings and use Pull/Apply.
4. Place BOAR Automation directly before BOAR + Strex. Verify separate A/B lanes and that MIDI play/thru settings do not disable the private automation frames.
5. Run BOAR Wave Menu on selected pitch/strength envelope points. Confirm the selected unit matches the bank's tuning mode.
