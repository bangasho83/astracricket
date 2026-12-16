"""Run from the project root after compiling art/render.cpp to ./rig."""
import os, subprocess, sys, concurrent.futures, ctypes
from PIL import Image
from pathlib import Path
out=Path('pages')
out.mkdir(exist_ok=True)
master=Image.open("art/bowler/masters-lean.png").convert("RGBA")
assert master.size==(1166,1349)
(out/"paint.rgba").write_bytes(master.tobytes())
def sheet(label,role,times,w,cols):
    filename=out/(label+'.webp')
    canvas=Image.new('RGBA',(w*cols,w*((len(times)+cols-1)//cols)))
    def frame(it):
        i,t=it
        path=out/(label+str(i)+'.raw')
        subprocess.run(['./rig',str(role),str(t),str(w),path,'2'],check=True)
        image=Image.frombytes('RGBA',(w,w),path.read_bytes())
        path.unlink()
        return i,image
    with concurrent.futures.ThreadPoolExecutor(2) as pool:
        for i,image in pool.map(frame,enumerate(times)):
            canvas.paste(image,(i%cols*w,i//cols*w))
    canvas.save(filename,quality=92,method=4)
    print(filename,filename.stat().st_size,flush=True)
if 'bat' in sys.argv:
    sheet('lift',1,[-2+i/20 for i in range(41)],288,7)
    for i in range(5):
        sheet('swing'+str(i),i,[min(965,t*16) for t in range(62)],288,8)
if 'field' in sys.argv:
    sheet('field',5,range(36),240,6)
if 'field' in sys.argv or 'pace' in sys.argv:
    for i in range(4):
        sheet('bowl'+str(i),9,[-1440+(i*45+j)*16 for j in range(45)],288,7)
