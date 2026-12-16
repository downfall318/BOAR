"""Moving-pole coordinate-search regression. Requires NumPy.
Tests the pole search with fixed known gains and fully supported targets;
does not test observation extraction or JSFX host execution.
"""
import numpy as np
sr=48000;n=24;m=96
f=100*120**((np.arange(n)+.5)/n)
probe=100*120**((np.arange(m)+.5)/m)
w=2*np.pi*probe/sr
def col(i,lf,lq):
    a=2*np.pi*f[i]*np.exp(lf)/sr
    r=np.exp(-a/(2*4.8*np.exp(lq)))
    def h(w):
        return .5*(1/(1-r*np.exp(1j*(a-w)))+1/(1-r*np.exp(-1j*(a+w))))
    return h(w)/abs(h(a))
H=np.column_stack([col(i,0,0) for i in range(n)])
norm=np.sum(abs(H)**2)
i=11;g=np.full(n,.015);g[i]=.72;g[i+1]=.12
for targetlf,targetlq in [(0.0525,.3),(-.0525,-.3)]:
    target=abs(H@g+g[i]*(col(i,targetlf,targetlq)-H[:,i]))
    total=H@g;C=H.copy();lf=np.zeros(n);lq=np.zeros(n)
    orig=np.sqrt(np.mean((abs(total)-target)**2));pen=.015*norm/n
    for df,dq in [(.035,.2),(.0175,.1)]:
        for j in range(1,n-1):
            if g[j]<=.025:continue
            def cost(a,b):
                cc=col(j,a,b)
                z=total+g[j]*(cc-C[:,j])
                return np.sum((abs(z)-target)**2)+pen*(1.35*(a/.075)**2+.47*(b/.405)**2),cc,z
            base,*_=cost(lf[j],lq[j]);best=base;choice=None
            for a,b in [(lf[j]+df,lq[j]),(lf[j]-df,lq[j]),(lf[j],lq[j]+dq),(lf[j],lq[j]-dq)]:
                a=np.clip(a,-.075,.075);b=np.clip(b,-.405465,.405465)
                c,cc,z=cost(a,b)
                if c<best-5e-7:best=c;choice=a,b,cc,z
            if choice is not None:lf[j],lq[j],C[:,j],total=choice
    final=np.sqrt(np.mean((abs(total)-target)**2))
    print('target',targetlf,targetlq,'fit',lf[i],lq[i],'RMS',orig,final)
    assert final<orig
    assert lf[i]*targetlf>0 and lq[i]*targetlq>0
    assert np.max(abs(lf))<=.075 and np.max(abs(lq))<=.405465
