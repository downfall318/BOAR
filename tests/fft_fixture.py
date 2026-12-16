"""Synthetic, anti-phase stereo damped modes with known decay constants."""
from pathlib import Path
import math, struct, wave
p = Path("Data/BOAR/fft-modal.wav")
p.parent.mkdir(parents=True, exist_ok=True)
rate = 48000
with wave.open(str(p), "wb") as w:
    w.setparams((2, 2, rate, 0, "NONE", "NONE"))
    for i in range(rate):
        t = i/rate
        v = .48*math.exp(-8*t)*math.sin(math.tau*150*t)
        v += .30*math.exp(-18*t)*math.sin(math.tau*700*t)
        x = round(32767*v)
        w.writeframesraw(struct.pack("<hh", x, -x))
print(p)
