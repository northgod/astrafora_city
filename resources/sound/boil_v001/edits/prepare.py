"""Rebuild the short spray layer over the isolated surface slap. 48 kHz mono."""
import subprocess,numpy as np,soundfile as sf
from scipy.signal import butter,sosfilt
from pathlib import Path
h=48000
src=Path(__file__).resolve().parents[1]
a=np.frombuffer(subprocess.check_output(['ffmpeg','-v','error','-i',str(src/'strike.mp3'),'-f','f32le','-ar','48000','-ac','1','-']),dtype='<f4')
x=a[round(.285*h):round(1.005*h)].copy().astype(float)
n=len(x)
t=np.arange(n)/h
rng=np.random.default_rng(710438)
def band(z,lo,hi):return sosfilt(butter(2,[lo,hi],fs=h,btype='bandpass',output='sos'),z)
def spray(start,attack,decay,lo,hi):
 tt=np.maximum(0,t-start)
 z=band(rng.normal(size=n),lo,hi)
 return z/np.std(z)*(1-np.exp(-tt/attack))*np.exp(-tt/decay)
# Keep the original gulp. Scatter the short droplet attacks after the initial snap.
x=band(x,90,11500)*np.clip(t/.006,0,1)*np.clip((.61-t)/.23,0,1)
y=.85*x+.041*spray(.013,.006,.051,1450,7100)+.054*spray(.023,.004,.044,440,2240)+.032*spray(.055,.014,.083,1550,5900)
for i in range(64):
 s=.021+rng.beta(1.44,3)*.444
 y+=rng.uniform(.008,.057)*spray(s,.00031,rng.uniform(.002,.012),rng.uniform(800,2800),rng.uniform(4200,9360))
 dt=np.maximum(0,t-s)
 y+=rng.uniform(.006,.029)*np.sin(2*np.pi*rng.uniform(820,3800)*dt*(1+5*dt))*np.exp(-dt/.0045)
y*=np.clip((.72-t)/.14,0,1)
y*=.75/max(abs(y))
print(n,max(abs(y)),abs(y).argmax()/h,20*np.log10(np.std(y[:12000])))
out=src/'edits'
sf.write(out/'boil.wav',y,h,subtype='PCM_24')
(out/'boil.pcm').write_bytes(np.rint(np.clip(y,-1,1)*32767).astype('<i2').tobytes())
