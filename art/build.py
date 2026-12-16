"""Pack sparse RGBA animations into WebP texture pages and embed in the game."""
import base64,json,io
from pathlib import Path
from PIL import Image
assets,frames={},{}
for p in sorted(Path('pages').glob('*.webp')):
    if p.stem not in ("bowl0","bowl1","bowl2","bowl3"): continue
    src=Image.open(p).convert('RGBA')
    w=288
    items=[]
    for row in range(0,src.height,w):
        for col in range(0,src.width,w):
            tile=src.crop((col,row,col+w,row+w))
            box=tile.getbbox()
            if box:
                items.append((len(items),tile.crop(box),box[0]-w/2,box[1]-w*240/264))
    rects=[None]*len(items)
    page=Image.new('RGBA',(1360,3072))
    x=y=height=0
    for i,tile,a,b in sorted(items,key=lambda it:-it[1].height):
        if x+tile.width+8>page.width:
            x=0;y+=height;height=0
        height=max(height,(tile.height+11)//4*4)
        assert y+height<=page.height
        page.paste(tile,(x+4,y+4))
        rects[i]=[x,y,tile.width+8,tile.height+8,a-4,round(b-4,3)]
        x+=(tile.width+11)//4*4
    buf=io.BytesIO()
    page.crop((0,0,page.width,y+height)).save(buf,format='WEBP',quality=96,method=4)
    assets[p.stem]=base64.b64encode(buf.getvalue()).decode()
    frames[p.stem]=rects
    print(p.stem,len(items),y+height)
# Pad illustrated cels for texture filtering. The origin is at pitch level.
def illustrated(name,cols,rows,width,anchor):
    drive=Image.open('art/'+name+'.png').convert('RGBA')
    assert drive.size==(cols*width,rows*450)
    stride=(width+13)//4*4
    page=Image.new('RGBA',(cols*stride,rows*460))
    frames[name]=[]
    for i in range(cols*rows):
        x,y=i%cols*width,i//cols*450
        u,v=i%cols*stride,i//cols*460
        page.paste(drive.crop((x,y,x+width,y+450)),(u+5,v+5))
        frames[name].append([u,v,stride,460,-anchor-5,-437])
    buf=io.BytesIO()
    page.save(buf,format='WEBP',quality=94,method=5)
    assets[name]=base64.b64encode(buf.getvalue()).decode()
illustrated('straight',5,4,310,132)
illustrated('offdrive',4,3,380,226)
illustrated('legdrive',4,4,370,166)
illustrated('offcut',4,4,350,240)
illustrated('legcut',4,4,370,171)
illustrated("field",4,4,360,180)
frames["field"]=frames["field"][:13]
assert len(assets)==10
# Keep the game self-contained. Replace only its generated sprite declaration.
game = Path('index.html')
source = game.read_text()
start = source.index('const assets=')
end = source.index('\nconst sheets=', start)
payload = 'const assets='+json.dumps(assets)+',frames='+json.dumps(frames)
game.write_text(source[:start]+payload+source[end:])
