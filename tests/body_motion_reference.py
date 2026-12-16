"""Numerical reference for pitch-relative motion and fixed-pole fitting.
No REAPER/ysfx dependency. Not an integration test.
"""
import math, cmath
N=24; M=96; SR=48000; DT=.02
centers=[100*120**((i+.5)/N) for i in range(N)]
freqs=[100*120**((i+.5)/M) for i in range(M)]
angles=[math.tau*f/SR for f in centers]; radii=[math.exp(-a/(2*4.8)) for a in angles]
def H(a,r,w):
    return .5*(1/(1-r*cmath.exp(1j*(a-w)))+1/(1-r*cmath.exp(-1j*(a+w))))
h=[[H(a,r,math.tau*f/SR)/abs(H(a,r,a)) for a,r in zip(angles,radii)] for f in freqs]
fn=sum(abs(z)**2 for row in h for z in row)
def response(g): return [sum(z*x for z,x in zip(row,g)) for row in h]
def fit(target,prior=None,prev=None,steps=100):
    g=[.20]*N if prior is None else prior[:]
    ridge=0 if prior is None else .015*fn/N
    temporal=ridge*.5
    def obj(g):
        return sum((abs(z)-t)**2 for z,t in zip(response(g),target))+ridge*sum((x-y)**2 for x,y in zip(g,prior or g))+temporal*sum((x-y)**2 for x,y in zip(g,prev or g))
    err=obj(g); step=1/fn
    for _ in range(steps):
        e=[(abs(z)-t)*z/max(1e-10,abs(z)) for z,t in zip(response(g),target)]
        grad=[sum((row[i].conjugate()*d).real for row,d in zip(h,e))+ridge*(g[i]-(prior or g)[i])+temporal*(g[i]-(prev or g)[i]) for i in range(N)]
        for _ in range(8):
            c=[max(0 if prior is None else .5*prior[i], min(1 if prior is None else min(1,2*prior[i]+.025), x-step*d)) for i,(x,d) in enumerate(zip(g,grad))]
            ne=obj(c)
            if ne<=err: g,err=c,ne;step=min(1,1.2*step);break
            step*=.5
        else: break
    return g
# Two pitches have different static harmonic sampling/coloration biases. Each
# is heard in both body states. A third segment has no usable observations.
obs=[]
for i in range(250):
    pitch=0 if i//25%2==0 else 1
    state=-1 if i<100 else 1
    valid=not 200<=i<225
    vals=[]; weights=[]
    for j,f in enumerate(centers):
        bias=.28*math.sin(j*.7+pitch*2)
        shape=.6*(math.exp(-.5*(math.log(f/850)/.25)**2)-math.exp(-.5*(math.log(f/2800)/.3)**2))
        vals.append(bias+state*shape);weights.append((.65 if (j+pitch)%3 else .18) if valid else 0)
    obs.append((pitch,vals,weights))
def delta_at(at, observations):
    sums=[0.]*N; weights=[0.]*N
    for i,(p,values,ws) in enumerate(observations):
        tw=max(0,1-abs(i-at)*DT/.18)
        if not tw:continue
        for j,w in enumerate(ws):
            if not w:continue
            ref=[(v[j],w2[j]) for k,(p2,v,w2) in enumerate(observations) if p2==p and k!=i]
            den=sum(x[1] for x in ref)
            if den<=.35:continue
            d=values[j]-sum(a*b for a,b in ref)/den
            ww=w*tw*min(1,den/2);sums[j]+=ww*max(-1,min(1,d));weights[j]+=ww
    ds=[]; cs=[]
    for j in range(N):
        d=sum(sums[k]*(1 if k==j else .45) for k in range(max(0,j-1),min(N,j+2)))
        den=sum(weights[k]*(1 if k==j else .45) for k in range(max(0,j-1),min(N,j+2)))
        conf=den/(den+2);cs.append(conf);ds.append(max(-.69,min(.69,d/max(den,1e-8)))*conf)
    total=sum(cs);avg=sum(c*d for c,d in zip(cs,ds))/max(1e-8,total)
    return [math.copysign(max(0,abs(d-c*avg)-.035),d-c*avg)*min(1,min(at,len(observations)-1-at)*DT/.1) if total>=2 else 0 for c,d in zip(cs,ds)]
static=[.40+.12*math.exp(-.5*(math.log(f/850)/.35)**2) for f in freqs];prior=fit(static)
def target(ds):
    out=[]
    for f,t in zip(freqs,static):
        idx=N*math.log(f/100)/math.log(120)-.5;j=math.floor(idx);z=idx-j
        d=(ds[j]*(1-z) if 0<=j<N else 0)+(ds[j+1]*z if 0<=j+1<N else 0)
        out.append(t*math.exp(d))
    return out
def rms(g,t): return math.sqrt(sum((20*math.log10(max(.001,abs(z))/max(.001,a)))**2 for z,a in zip(response(g),t))/M)
for at in (40,140):
    ds=delta_at(at,obs); t=target(ds);g=fit(t,prior,prior,18)
    print(f'Frame {at}: target motion {max(map(abs,ds))*20/math.log(10):.3f} dB; RMS static {rms(prior,t):.3f}, local {rms(g,t):.3f} dB')
    assert rms(g,t)<rms(prior,t)
    assert max(map(abs,ds))<=.69
no_motion=[(p,[.28*math.sin(j*.7+p*2) for j in range(N)],w) for p,v,w in obs]
assert max(map(abs,delta_at(40,no_motion)))<1e-8
assert max(map(abs,delta_at(212,obs)))==0
assert max(map(abs,delta_at(0,obs)))==0
print('PASS: pitch-only differences, missing observations and loop endpoint revert to baseline')
