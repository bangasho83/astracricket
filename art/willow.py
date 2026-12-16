"""Rebuild the embedded contact bank from the supplied cricket shots compilation."""
import base64,sys,subprocess
import numpy as np
from scipy.signal import butter,sosfilt,resample_poly
from pathlib import Path
fs=24000
raw=np.frombuffer(subprocess.check_output(['ffmpeg','-loglevel','error','-i',sys.argv[1],'-ac','1','-ar',str(fs),'-f','f32le','-']),'<f4')
clips={}
for name,t in [('drive',38.965),('straight',31.21),('cut',154.045),('slice',158),('edge',34.02)]:
    i=round(t*fs)
    x=raw[i-480:i+1440].astype(float)
    # Reject wind and bass rumble. Thin the cover drive for a glancing edge.
    x=sosfilt(butter(2,1050 if name=='edge' else 140,'highpass',fs=fs,output='sos'),x)
    onset=np.where(abs(x)>.15*max(abs(x)))[0][0]-20
    x=x[onset:onset+960]
    x[:16]*=np.linspace(0,1,16)
    x[300:]*=np.cos(np.linspace(0,np.pi/2,len(x)-300))**4
    if name!='edge':
        # Recover some body beneath the microphone's bright transient.
        x+=.65*sosfilt(butter(2,700,fs=fs,output='sos'),x)
        x=resample_poly(x,110 if name in ('drive','straight') else 104,100)
    x/=np.max(abs(x))
    y=np.zeros(4200)
    y[:len(x)]=x
    for ms,level in [(12,.16),(23,.095),(49,.067),(79,.045),(112,.024)]:
        k=ms*24
        y[k:k+len(x)]+=level*sosfilt(butter(1,3700,fs=fs,output='sos'),x)
    y*=.98/max(abs(y))
    clips[name]=base64.b64encode(np.round(y*32767).astype('<i2').tobytes()).decode()
p=Path('index.html')
s=p.read_text()
import json
s=s[:s.index(' const willowPCM=')]+' const willowPCM='+json.dumps(clips)+'\n'+s[s.index(' for(const [key,pcm]'):]
p.write_text(s)
