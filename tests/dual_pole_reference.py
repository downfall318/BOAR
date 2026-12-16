"""Dependency-free reference for the rank-two complex pole normal equations.
This is a numerical test, not a JSFX-host integration test.
"""
import cmath
import math

rate = 48000
carrier = 150
win = 1920
step = 240
x = [
    round(32767 * (
        .48 * math.exp(-8*i/rate)*math.sin(math.tau*147*i/rate)
        + .30 * math.exp(-15*i/rate)*math.sin(math.tau*153*i/rate+.4)
    ))/32767 for i in range(rate)
]
z = []
for at in range(4800, 4800+49*step, step):
    n0 = at-win//2
    z.append(sum(
        x[n0+i]*(.5-.5*math.cos(math.tau*i/win))
        *cmath.exp(-1j*math.tau*carrier*(n0+i)/rate)
        for i in range(win)
    ))
a,b,y = z[1:-1],z[:-2],z[2:]
def dot(a,b):
    return sum(u.conjugate()*v for u,v in zip(a,b))
g11,g22 = dot(a,a).real,dot(b,b).real
g = dot(a,b)
h1,h2 = dot(a,y),dot(b,y)
det = g11*g22-abs(g)**2
assert det>1e-6*g11*g22
aa=(g22*h1-g*h2)/det
bb=(g11*h2-g.conjugate()*h1)/det
disc=cmath.sqrt(aa*aa+4*bb)
roots=[(aa-disc)/2,(aa+disc)/2]
pole=dot(z[:-1],z[1:])/dot(z[:-1],z[:-1])
e1=sum(abs(v-pole*u)**2 for u,v in zip(a,y))
e2=sum(abs(v-aa*u-bb*w)**2 for u,w,v in zip(a,b,y))
print("Relative rank-two/rank-one prediction error:",e2/e1)
assert e2/e1<.15
for p,(expected,expected_decay) in zip(sorted(roots,key=cmath.phase),[(147,8),(153,15)]):
    f=carrier+cmath.phase(p)*rate/(math.tau*step)
    decay=-math.log(abs(p))*rate/step
    q=math.pi*f/decay
    print(f"{f:.5f} Hz, decay {decay:.5f}/s, Q {q:.5f}")
    assert abs(f-expected)<.1
    assert abs(decay/expected_decay-1)<.02
