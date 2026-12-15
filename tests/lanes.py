"""Simulate the extended JSFX parameters for the 64-slider ysfx host."""
from pathlib import Path
s=Path('BOAR.jsfx').read_text()
for i in range(65,257):
    assert f'slider{i}:0.5<' in s
s=s.replace('ap[1]=hasLanes ? slider(ai) : 0.5;', '''ap[1]=ai==65 ? testPitch : ai==129 ? testStrength : ai==193 ? testQ : 0.5;''')
s=s.replace('time_precise()-previewStamp','testClock-previewStamp')
s=s.replace('firsthz=firstMix','trialMeasuredQ=voices[10];trialMeasuredGain=voices[11];firsthz=firstMix')
Path('lanetest.jsfx').write_text(s)
