"""Prepare game-only footfall mix from Mixkit WAV recordings 1232 and 1921."""
from pathlib import Path
import numpy as np,sys,subprocess,json,base64
from scipy.signal import butter,sosfilt
def load(k):
 return np.frombuffer(subprocess.check_output(['ffmpeg','-loglevel','error','-i',str(Path(sys.argv[1])/f'{k}.wav'),'-ar','24000','-ac','1','-f','f32le','-']),'<f4')
run,grass=load(1232),load(1921)
def crop(x,t):
 i=round(24000*t)-720
 y=sosfilt(butter(2,[112,3200],btype='bandpass',fs=24000,output='sos'),x[i:i+3840])
 y*=np.minimum(1,np.arange(len(y))/430)*np.minimum(1,np.arange(len(y))[::-1]/2350)**2
 return y/np.sqrt(np.mean(y*y))
clips={}
for j,(a,b) in enumerate(zip([.18,.9,4.56,6.48,2.36,9.8],[5.16,2.04,7.82,8.24,6.94,9.12])):
 fraction=.68 if j>=4 else .39
 m=crop(run,a)*fraction+crop(grass,b)*(1-fraction)
 m*=.014/np.sqrt(np.mean(m*m))
 clips['step'+str(j)]=base64.b64encode(np.round(m*32767).astype('<i2').tobytes()).decode()
p=Path('index.html')
s=p.read_text()
p.write_text(s[:s.index(' const footPCM=')]+' const footPCM='+json.dumps(clips)+'\n'+s[s.index(' for(const [key,pcm]'):])
