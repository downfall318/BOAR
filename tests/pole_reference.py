"""Dependency-free numeric check of the isolated complex pole estimator.
This tests the equations, not the JSFX runtime. Run from the repository root.
"""
import cmath
import math

rate = 48000
x = [
    round(32767 * (
        .48 * math.exp(-8*i/rate)*math.sin(math.tau*150*i/rate)
        + .30 * math.exp(-18*i/rate)*math.sin(math.tau*700*i/rate)
    ))/32767 for i in range(rate)
]
for f, decay_expected, start in ((150,8,.13),(700,18,.10)):
    win = 2*int(max(.012*rate,min(.06*rate,6*rate/f))/2)
    step = 240
    values = []
    for at in range(round(start*rate),round((start+.16)*rate)+1,step):
        n0 = at-win//2
        z = sum(
            x[n0+i]*(.5-.5*math.cos(math.tau*i/win))
            *cmath.exp(-1j*math.tau*f*(n0+i)/rate)
            for i in range(win)
        )
        values.append(z)
    cross = sum(b*a.conjugate() for a,b in zip(values,values[1:]))
    den = sum(abs(a)**2 for a in values[:-1])
    energy = sum(abs(a)**2 for a in values[1:])
    pole = cross/den
    hz = f+cmath.phase(pole)*rate/(math.tau*step)
    decay = -math.log(abs(pole))*rate/step
    q = math.pi*hz/decay
    expected = math.pi*f/decay_expected
    coherence = abs(cross)**2/(den*energy)
    print(f"{f} Hz: estimated {hz:.4f} Hz, Q {q:.4f}, expected {expected:.4f}, coherence {coherence:.8f}")
    assert abs(q/expected-1)<.02
    assert coherence>.98
