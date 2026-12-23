import subprocess,numpy as np,sys
from concurrent.futures import ThreadPoolExecutor
def one(p):
    b=subprocess.run(['ffmpeg','-v','error','-i',p,'-vf','scale=90:160,fps=30','-f','rawvideo','-pix_fmt','rgb24','-'],capture_output=True).stdout
    F=np.frombuffer(b,np.uint8).reshape(-1,160,90,3).astype(float); d=np.abs(np.diff(F,axis=0)).mean((1,2,3)); mx=F.max(3); mn=F.min(3)
    return f"{p[-28:]:30s} still {np.mean(d<.35)*100:5.1f}%  median motion {np.median(d):5.2f}  brightness {F.mean():4.0f}  sat {((mx-mn)/np.maximum(mx,1)).mean():.2f}  blown {np.mean(mn>250)*100:.1f}%"
with ThreadPoolExecutor(6) as e: print('\n'.join(e.map(one,sys.argv[1:])))
