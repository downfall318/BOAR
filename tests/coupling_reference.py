"""FFT v3.5.0 coupled modal response reference. Requires NumPy.
Tests the exact transfer, signed bounded search and unforced stability.
This is not a JSFX-host or end-to-end WAV analysis test.
"""
import numpy as np
sr=48000
f=np.array([850.,1038.]);Q=np.array([4.8,4.8]);g=np.array([.45,.38])
theta=2*np.pi*f/sr;r=np.exp(-theta/(2*Q))
def center(a,r):
    return 2/abs(1/(1-r)+1/(1-r*np.exp(-2j*a)))
k=np.array([center(a,b) for a,b in zip(theta,r)])
probe=np.geomspace(100,12000,96);w=2*np.pi*probe/sr
def branch(a,rate,w):
    A,B=r[:,None]*np.exp(1j*(a[:,None]-w))
    c=np.cos(rate/sr);t=np.sin(rate/sr)
    return (g@k+k[1]*(t*g[0]-c*g[1])*A+k[0]*(-c*g[0]-t*g[1])*B)/(1-c*(A+B)+A*B)
def response(rate,w=w):
    return .5*(branch(theta,rate,w)+branch(-theta,rate,w))
lim=min(600,.18*2*np.pi*(f[1]-f[0]),.7*np.pi*min(f/Q))
true_rate=.75*lim
z=k.astype(complex);ys=[]
c=np.cos(true_rate/sr);t=np.sin(true_rate/sr);R=np.array([[c,t],[-t,c]])
for _ in range(12000):
    ys.append(np.dot(g,z.real))
    z=r*np.exp(1j*theta)*(R@z)
meas=np.exp(-1j*w[:,None]*np.arange(len(ys)))@ys
err=np.max(abs(meas-response(true_rate)))
print('complex transfer maximum error',err)
assert err<1e-10
H=np.column_stack([.5*(1/(1-r[i]*np.exp(1j*(theta[i]-w)))+1/(1-r[i]*np.exp(-1j*(theta[i]+w))))*k[i] for i in range(2)])
pen=.004*np.sum(abs(H)**2)/24/.75
for truth in (true_rate,-true_rate):
    target=abs(response(truth))
    base=np.sum((abs(response(0))-target)**2)
    def obj(rate):
        return np.sum((abs(response(rate))-target)**2)+pen*1.25*(rate/lim)**2
    chosen=min([0]+[lim*j/4*s for j in range(1,5) for s in (-1,1)],key=obj)
    before=np.sqrt(base/len(w))
    after=np.sqrt(np.mean((abs(response(chosen))-target)**2))
    print('true rate',truth,'selected',chosen,'rms',before,after,'objective',base,obj(chosen))
    assert chosen*truth>0 and after<before and obj(chosen)<base-max(1e-6,.005*base)
z=np.array([1+.3j,-.2+.5j]);prev=np.vdot(z,z).real
for n in range(48000):
    a=lim*np.sin(2*np.pi*7*n/sr)/sr;c=np.cos(a);t=np.sin(a)
    z=r*np.exp(1j*theta)*np.array([c*z[0]+t*z[1],c*z[1]-t*z[0]])
    energy=np.vdot(z,z).real
    assert energy<=prev+1e-14
    prev=energy
print('PASS: time-varying unforced network energy never increased')
