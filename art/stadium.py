"""Prepare the game's crowd mix from local Mixkit SFX WAVs. Pass the input folder as argv[1]."""
import numpy as np,base64,json,sys,subprocess
from pathlib import Path
from scipy.signal import butter,sosfilt,resample_poly
rate=12000
def samples(s):return round(s*rate)
def load(i):
 f=Path(sys.argv[1])/f'{i}.wav'
 x=np.frombuffer(subprocess.check_output(['ffmpeg','-loglevel','error','-i',str(f),'-ar',str(rate),'-ac','1','-f','f32le','-']),'<f4')
 return sosfilt(butter(2,145,'high',fs=rate,output='sos'),x)
joy,disappointment,yell,victory,claps=map(load,[3022,463,2110,462,354])
def layer(src,offset,length,cutoff=3800,speed=1):
 x=resample_poly(src[samples(offset):],100,round(100*speed))[:samples(length)]
 assert len(x)==samples(length)
 x=sosfilt(butter(3,cutoff,fs=rate,output='sos'),x)
 return x/max(np.sqrt(np.mean(x[:len(x)//1200*1200].reshape(-1,1200)**2,axis=1)))
clips={}
def save(name,x,level,attack=.07,release=.6):
 t=np.arange(len(x))/rate
 if name!='stands':
  x*=np.sin(np.clip(t/attack,0,1)*np.pi/2)**2*np.sin(np.clip((len(x)/rate-t)/release,0,1)*np.pi/2)**2
 x*=level
 assert abs(x).max()<.9
 clips[name]=base64.b64encode(np.round(np.sign(x)*np.log1p(255*abs(x))/np.log(256)*127).astype('i1')).decode()
# Diffuse, distant stands. Overlap the ends with equal power.
x=layer(victory,.92,8,1020,.79)+.33*layer(joy,3,8,1330,.89)
n=samples(1.3);p=np.linspace(0,np.pi/2,n)
x[:n]=x[:n]*np.sin(p)+x[-n:]*np.cos(p)
save('stands',x[:-n],.006)
save('applause',layer(claps,.34,1.6,3600),.026,.12,.98)
save('four',layer(yell,.23,2.65,2600,.88)*.64+layer(victory,.41,2.65,3200,.92)*.48,.072,.12,1.65)
save('six',layer(victory,.45,3.3,3500,.96)*.79+layer(joy,7.58,3.3,2900)*.56,.095,.16,2.15)
# Mixkit 463, Crowd disappointment long boo. Keep the first swell, without claps.
groan=layer(disappointment,2.23,1.55,2900,.96)
save('wicket',groan,.091,.09,1.06)
p=Path('index.html')
s=p.read_text()
a=s.index(' const stadium=')+len(' const stadium=')
b=s.index('\n',a)
p.write_text(s[:a]+json.dumps(clips)+s[b:])
