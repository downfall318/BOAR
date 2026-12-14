"""Run from repository root in a fresh checkout. No dependencies."""
from pathlib import Path
import sys, wave, struct, math
stereo = 'sweep' in sys.argv
rate = 44100 if stereo else 48000
path = Path('Data/BOAR/test.wav')
path.parent.mkdir(parents=True, exist_ok=True)
with wave.open(str(path), 'wb') as wav:
    wav.setparams((2 if stereo else 1, 2, rate, 0, 'NONE', 'NONE'))
    for i in range(rate):
        t = i / rate
        phase = (220 + 330*t if stereo else 440)*t
        sample = struct.pack('<h', int(20000*math.sin(math.tau*phase)))
        wav.writeframesraw(sample*wav.getnchannels())
