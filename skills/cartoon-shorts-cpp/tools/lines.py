"""Outline thickness and light side, read from pixels. One face per line on standard input:  picture.jpg  head_x  head_y  head_radius  label   (all three as fractions of the picture WIDTH)"""
import sys, subprocess, numpy as np
def rd(p):
    w,h=map(int,subprocess.run(['ffprobe','-v','error','-show_entries','stream=width,height','-of','csv=p=0',p],capture_output=True,text=True).stdout.strip().split(',')[:2]); return np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',p,'-frames:v','1','-f','rawvideo','-pix_fmt','rgb24','-'],capture_output=True).stdout,np.uint8).reshape(h,w,3).astype(float)
def one(p,cx,cy,r,lab):
    a=rd(p); W=a.shape[1]; g=a.mean(2); X,Y,R=cx*W,cy*W,r*W; th=[]
    for ang in np.linspace(0,2*np.pi,120,endpoint=False):
        rr=np.arange(R*.8,R*1.25,.25); v=g[np.clip((Y+np.sin(ang)*rr).astype(int),0,a.shape[0]-1),np.clip((X+np.cos(ang)*rr).astype(int),0,W-1)]; d=v<75
        if d.any():
            i=np.argmax(d); j=i
            while j<len(d) and d[j]: j+=1
            if j<len(d) and i>0: th.append((j-i)*.25/(2*R)*100)
    s=lambda x,y:g[int(Y+y*R)-3:int(Y+y*R)+3,int(X+x*R)-3:int(X+x*R)+3].mean(); q={'left':s(-.8,-.12),'right':s(.8,-.12),'top':s(0,-.72) ,'bottom':s(0,.78)}
    print(f"{lab:22s} outline {np.median(th):4.1f} % of head width   edge brightness left {q['left']:.0f} right {q['right']:.0f} top {q['top']:.0f} bottom {q['bottom']:.0f}  -> light from the {'left' if q['left']>q['right']+3 else 'right' if q['right']>q['left']+3 else 'front'}, {'above' if q['top']>q['bottom']+3 else 'level'}")
for l in sys.stdin.read().strip().split('\n'):
    p,a,b,c,n=l.split(None,4); one(p,float(a),float(b),float(c),n)
