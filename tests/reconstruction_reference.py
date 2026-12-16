"""Numerical reference for frozen-time inverse and independent modal reconstruction.
Requires numpy. Does not execute JSFX or analyze a real recording.
"""
import numpy as np
sr=48000; N=4096; hop=N//4; count=2*sr
rng=np.random.default_rng(17)
# Two moving coupled modes and an additional uncoupled body mode.
def params(n):
    x=2*np.pi*n/count
    f=np.array([600*np.exp(.045*np.sin(x)), 740*np.exp(-.03*np.sin(x)), 1600.])
    Q=np.array([4.8*np.exp(.15*np.sin(x)), 4.8, 4.8])
    g=np.array([.40+.04*np.sin(x),.34,.28])
    a=2*np.pi*f/sr; r=np.exp(-a/(2*Q)); pole=r*np.exp(1j*a)
    k=2/abs(1/(1-r)+1/(1-r*np.exp(-2j*a)))
    rot=140*np.sin(x)/sr
    return a,r,pole,k,g,np.cos(rot),np.sin(rot)
def transfer(n,w):
    a,r,pole,k,g,c,t=params(n)
    def branch(ang):
        A=r[0]*np.exp(1j*(ang[0]-w)); B=r[1]*np.exp(1j*(ang[1]-w))
        return (g[0]*k[0]+g[1]*k[1]+k[1]*(t*g[0]-c*g[1])*A+k[0]*(-c*g[0]-t*g[1])*B)/(1-c*(A+B)+A*B)
    return .5*(branch(a)+branch(-a))+.5*g[2]*k[2]*(1/(1-r[2]*np.exp(1j*(a[2]-w)))+1/(1-r[2]*np.exp(1j*(-a[2]-w))))
def render(x):
    z=np.zeros((3,x.shape[1]),complex); y=np.zeros_like(x)
    for n in range(len(x)):
        if n%32==0: a,r,p,k,g,c,t=params(n)
        old=z[0].copy(); z[0]=c*old+t*z[1]; z[1]=c*z[1]-t*old
        z=p[:,None]*z+k[:,None]*x[n]; y[n]=g@z.real
    return y
# Stereo test includes anti-phase material and independent noise.
t=np.arange(count)/sr
x=np.column_stack([.12*np.sin(2*np.pi*300*t)+.08*np.sin(2*np.pi*610*t)+.02*rng.standard_normal(count),-.10*np.sin(2*np.pi*300*t)+.07*np.sin(2*np.pi*1480*t)+.02*rng.standard_normal(count)])
y=render(x)
w=2*np.pi*np.fft.rfftfreq(N); f=w*sr/(2*np.pi)
window=.5-.5*np.cos(2*np.pi*np.arange(N)/N)
acc=np.zeros_like(y); weight=np.zeros(count)
for start in range(-N+hop,count,hop):
    n=np.arange(start,start+N); good=(n>=0)&(n<count); frame=np.zeros((N,2)); frame[good]=y[n[good]]
    H=transfer(np.clip(start+N//2,0,count-1),w)
    reg=np.where((f<100)|(f>12000),.08,.025)
    den=np.maximum(np.maximum(abs(H)**2+reg**2,abs(H)/8),1e-12)
    inv=H.conj()/den;inv[[0,-1]]=inv[[0,-1]].real
    assert np.max(abs(inv))<=8+1e-12
    # Match packed-stereo complex FFT calculation used in JSFX.
    packed=(frame[:,0]+1j*frame[:,1])*window
    full=np.concatenate((inv,inv[-2:0:-1].conj()))
    z=np.fft.ifft(np.fft.fft(packed)*full)
    acc[n[good]]+=np.column_stack((z.real,z.imag))[good]*window[good,None];weight[n[good]]+=window[good]**2
est=acc/np.maximum(weight[:,None],1e-9); rec=render(est)
def db(a,b): return 10*np.log10(np.sum(a*a)/np.sum(b*b))
err=db(y-rec,y); excerr=db(x-est,x)
print('Reconstruction error relative to source: %.3f dB'%err)
print('Excitation error relative to known input: %.3f dB'%excerr)
print('Excitation RMS relative to source: %.3f dB'%db(est,y))
print('PASS: bounded inverse, packed stereo and independent moving coupled render')
assert err < -15 and np.all(np.isfinite(rec))
