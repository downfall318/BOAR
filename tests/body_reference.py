"""Numerical reference for fixed-frequency body pooling with known harmonic inputs.
Does not test pitch detection or the JSFX host.
"""
import math
N=24
lo,hi=100,12000
centers=[lo*(hi/lo)**((i+.5)/N) for i in range(N)]
stats=[[0.,0.] for i in range(N)]
for f0 in (196,220,247,294,330,392,440):
    for repeat in range(12):
        data=[]
        for n in range(1,min(48,int(hi/f0))+1):
            f=n*f0
            x=math.log(f/1000)
            body=1.2*math.exp(-.5*(math.log(f/850)/.18)**2)+.65*math.exp(-.5*(math.log(f/2800)/.25)**2)
            y=-.9*x+body-3
            data.append((f,x,y,math.exp(y)))
        top=max(p[3] for p in data)
        data=[(f,x,y,max(.12,min(1,math.sqrt(a/top)))) for f,x,y,a in data if a>top*.012]
        sw=sum(w for f,x,y,w in data)
        sx=sum(w*x for f,x,y,w in data)
        sy=sum(w*y for f,x,y,w in data)
        sxx=sum(w*x*x for f,x,y,w in data)
        sxy=sum(w*x*y for f,x,y,w in data)
        slope=max(-2.5,min(.5,(sw*sxy-sx*sy)/(sw*sxx-sx*sx)))
        offset=(sy-slope*sx)/sw
        for f,x,y,w in data:
            d=max(-2.1,min(2.1,y-offset-slope*x))
            idx=N*math.log(f/lo)/math.log(hi/lo)-.5
            k=math.floor(idx);frac=idx-k
            for j,v in ((k,1-frac),(k+1,frac)):
                if 0<=j<N:
                    weight=v*w/math.sqrt(1+repeat/8)
                    stats[j][0]+=weight*d
                    stats[j][1]+=weight
supported=[i for i,p in enumerate(stats) if p[1]>.05]
profile={}
for i in range(min(supported),max(supported)+1):
    v=den=0
    for j in range(max(min(supported),i-2),min(max(supported),i+2)+1):
        if stats[j][1]>.05:
            w=math.exp(-.8*(j-i)**2)*min(4,math.sqrt(stats[j][1]))
            v+=w*stats[j][0]/stats[j][1];den+=w
    if den>.08:profile[i]=v/den
peak=centers[max(profile,key=profile.get)]
print("Peak band:",peak,"Hz; reference 850 Hz; supported bands:",len(supported))
assert 650<peak<1100
