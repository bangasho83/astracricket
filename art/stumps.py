"""Build wicket foley from local Mixkit wood recordings, 24 kHz mono."""
import base64,sys,subprocess
import numpy as np
from scipy.signal import butter,sosfilt,resample_poly
from pathlib import Path
def load(n):
 return np.frombuffer(subprocess.check_output(['ffmpeg','-loglevel','error','-i',str(Path(sys.argv[1])/f'{n}.wav'),'-ar','24000','-ac','1','-f','f32le','-']),'<f4')
hit,drop,wood=map(load,[2182,3141,3136])
mix=np.zeros(12000)
def layer(x,offset,duration,delay,speed,low,gain):
 a=x[offset*24:(offset+duration)*24]
 a=resample_poly(a,100,speed)
 a=sosfilt(butter(2,[low,8900],fs=24000,btype='bandpass',output='sos'),a)
 a*=np.minimum(1,np.arange(len(a))/35)*np.minimum(1,np.arange(len(a))[::-1]/550)**2
 mix[delay*24:delay*24+len(a)]+=gain*a/max(abs(a))
layer(hit,42,161,0,113,140,1)
layer(drop,43,155,15,137,430,.34)
layer(wood,819,233,58,151,660,.28)
layer(drop,291,252,222,132,510,.115)
mix*=.97/max(abs(mix))
pcm=base64.b64encode(np.round(mix*32767).astype('<i2').tobytes()).decode()
p=Path('index.html')
s=p.read_text()
start=s.index(' // Wicket foley')
end=s.index('  const bytes=atob(pcm)',start)
s=s[:start]+""" // Wicket foley, Mixkit SFX Free License, wood recordings 2182, 3141 and 3136.
 const stumpPCM='"""+pcm+"""'
 for(const [key,pcm] of Object.entries({...willowPCM,...footPCM,stumps:stumpPCM})){
"""+s[end:]
p.write_text(s)
