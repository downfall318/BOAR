"""Reference for BOAR's modal center gain, complex response fit and impulse.
Uses standard Python; this does not execute the JSFX host.
"""
import cmath
import math

sr = 48000
n, m = 24, 96
centers = [100 * 120 ** ((i + .5) / n) for i in range(n)]
freqs = [100 * 120 ** ((i + .5) / m) for i in range(m)]
angles = [math.tau * f / sr for f in centers]
radii = [math.exp(-a / (2 * 4.8)) for a in angles]

def transfer(theta, r, w):
    return .5 * (1 / (1 - r * cmath.exp(1j * (theta-w))) +
                 1 / (1 - r * cmath.exp(-1j * (theta+w))))

def center_gain(theta, r):
    a, b = 1-r*math.cos(2*theta), r*math.sin(2*theta)
    d = a*a+b*b
    return 2 / math.hypot(1/(1-r)+a/d, b/d)

def envelope(f):
    return math.exp(1.2*math.exp(-.5*(math.log(f/850)/.18)**2) +
                    .65*math.exp(-.5*(math.log(f/2800)/.25)**2))

raw = [envelope(f) for f in centers]
top = max(raw)
g = [.325 * a/top for a in raw]
target = []
for f in freqs:
    idx = max(0, min(n-1, n*math.log(f/100)/math.log(120)-.5))
    i = int(idx)
    target.append(.65*(raw[i]+(idx-i)*(raw[min(i+1,n-1)]-raw[i]))/top)
H = [[center_gain(a,r)*transfer(a,r,math.tau*f/sr)
      for a,r in zip(angles,radii)] for f in freqs]

def response(g):
    return [sum(h*x for h,x in zip(row,g)) for row in H]

def loss(g):
    return sum((abs(z)-t)**2 for z,t in zip(response(g),target))

def rms_db(g):
    return math.sqrt(sum((20*math.log10(max(.001,abs(z))/max(.001,t)))**2
                         for z,t in zip(response(g),target))/m)

initial = rms_db(g)
err = loss(g)
initial_loss = err
step = 2/sum(abs(h)**2 for row in H for h in row)
for iteration in range(100):
    z = response(g)
    e = [(abs(v)-t)*v/max(1e-10,abs(v)) for v,t in zip(z,target)]
    grad = [sum((row[i].conjugate()*d).real for row,d in zip(H,e)) for i in range(n)]
    accepted = False
    for _ in range(8):
        candidate = [max(0,min(1,a-step*b)) for a,b in zip(g,grad)]
        next_err = loss(candidate)
        if next_err <= err:
            delta = err-next_err
            g,err = candidate,next_err
            step = min(1,step*1.15)
            accepted = True
            break
        step *= .5
    if not accepted or (iteration>=23 and delta<1e-9*max(1,initial_loss)):
        break
final = rms_db(g)
print(f'RMS magnitude error: {initial:.4f} -> {final:.4f} dB')
print(f'Weighted squared magnitude error reduction: {100*(1-err/initial_loss):.2f}%')
assert final < initial and final < 1.0
for q in (2.7, 4.8, 60, 1200):
    for f in (100, 1000, 12000):
        a = math.tau*f/sr
        r = math.exp(-a/(2*q))
        assert abs(abs(transfer(a,r,a))*center_gain(a,r)-1) < 1e-9
# Simulate the real-output modal recurrence, sum the weighted outputs,
# and compare selected DFT bins to the fitted complex transfer.
state = [complex(center_gain(a,r)) for a,r in zip(angles,radii)]
poles = [r*cmath.exp(1j*a) for a,r in zip(angles,radii)]
probes = (100, 850, 2800, 12000)
phasors = [1+0j]*len(probes)
rotations = [cmath.exp(-1j*math.tau*f/sr) for f in probes]
measured = [0j]*len(probes)
for _ in range(sr):
    sample = sum(a*z.real for a,z in zip(g,state))
    measured = [v+sample*p for v,p in zip(measured,phasors)]
    phasors = [a*b for a,b in zip(phasors,rotations)]
    state = [a*b for a,b in zip(state,poles)]
errors=[]
for f,v in zip(probes,measured):
    expected = sum(x*center_gain(a,r)*transfer(a,r,math.tau*f/sr)
                   for x,a,r in zip(g,angles,radii))
    errors.append(abs(v-expected))
print('Max complex error, recursive impulse vs formula:',max(errors))
assert max(errors)<1e-8
