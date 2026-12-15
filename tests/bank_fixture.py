from pathlib import Path
Path("Data/BOAR").mkdir(parents=True,exist_ok=True)
import wave,struct,math
with wave.open("Data/BOAR/test.wav","wb") as w:
    w.setparams((1,2,48000,0,'NONE','NONE'))
    for i in range(9600):
        value=sum(math.sin(math.tau*100*k*i/48000) for k in range(1,65))
        w.writeframesraw(struct.pack('<h',round(480*value)))
