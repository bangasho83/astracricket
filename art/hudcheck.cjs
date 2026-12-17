const {createCanvas,Image}=require('@napi-rs/canvas'),fs=require('fs'),assert=require('node:assert/strict')
global.Path2D=require('@napi-rs/canvas').Path2D
const page=fs.readFileSync('index.html','utf8').split('<script>')[1].split('</script>')[0]
const game=createCanvas(720,1296)
game.getBoundingClientRect=()=>({width:390,height:702,left:0,top:71})
const document={querySelector:()=>game,createElement:()=>createCanvas(1,1)}
const run=new Function('Image','document','requestAnimationFrame','window','assert','fs','performance',page+`
return spritesReady.then(async()=>{
assert(loaded)
const touch=(x,y)=>action({type:'pointerdown',clientX:x*390/240,clientY:71+y*702/432,preventDefault(){}})
const snap=name=>{if(process.env.HUD_DIR)fs.writeFileSync(process.env.HUD_DIR+'/'+name+'.png',canvas.toBuffer('image/png'))}
frame(1);snap('Start')
touch(120,330)
runs=16;outs=1;balls=8;history=['1','0','4','W','1','0','4','6']
deck[8]=over(false).find(d=>d.best===4);deliver()
performance.time=start+runup+180
frame(performance.time);snap('Chase')
touch(191,61);assert(settings&&paused)
frame(performance.time+340);snap('Settings')
touch(100,165);assert(!guide)
touch(100,233);assert(help);frame(performance.time+500);snap('Help')
touch(100,277);assert(!help&&settings)
performance.time+=560;touch(100,277);assert(!settings&&!paused)
assert.equal(performance.time-start-runup,180)
guide=true
function resultView(r,b,o,n,name){
 runs=r;balls=b;outs=o;history=({5:['4','2','W','6','0'],6:['4','1','W','6','W','2'],10:['4','2','1','W','0','1','6','1','1','4'],11:['4','2','1','W','0','1','6','1','1','4','3']})[b]
 deck[b]=over(false).find(d=>d.best===1);deliver()
 play={points:n==='W'?0:n,out:n==='W',miss:true,contact:incoming(flight),label:n==='W'?'BOWLED':'DOT BALL',reason:'Left alone',time:flight}
 stamp=start+runup+flight+300;settle();frame(stamp);snap(name)
}
resultView(12,5,1,0,'Over');assert(overBreak())
frame(stamp+1400);assert(overBreak())
frame(stamp+2200);assert.equal(phase,'play')
resultView(20,10,1,0,'Last')
assert.equal(scoreLine(),'FINAL BALL  •  4 TO WIN')
next();frame(start+runup+90);snap('Final-ball')
history=['4','2','1','W','0','1','6','1','1','4','0']
runs=20;outs=1;balls=11
play={points:6,out:false,label:'SIX',path:[{x:0,y:74}]};settle();next()
assert.equal(scoreLine(),'Won on the last ball');assert.equal(phase,'end')
frame(start+5000);snap('Win')
const navigator=window.navigator={}
let payload,copied,downloaded
cardFile={name:'Astra-Cricket.png',type:'image/png'}
navigator.canShare=data=>data.files[0]===cardFile
const make=document.createElement
document.createElement=name=>name==='a'?{click(){downloaded=this.href}}:make(name)
navigator.share=async data=>{payload=data}
const pressShare=y=>{touch(183,y);canvas.onclick()}
pressShare(400);assert(shareMenu);assert.equal(payload,undefined)
frame(start+5100);snap('Share-options')
pressShare(160);await Promise.resolve()
assert.deepEqual(Object.keys(payload),['files'])
assert.equal(payload.files[0],cardFile);assert(!shareMenu)
pressShare(400);pressShare(209);await Promise.resolve()
assert.equal(payload.files[0],cardFile)
assert.equal(payload.url,'https://astracricket.com/')
assert(payload.text.includes("26/1"))
navigator.clipboard={writeText:async data=>{copied=data}}
navigator.share=async()=>{throw {name:'AbortError'}}
pressShare(400);pressShare(160);await Promise.resolve()
assert(shareMenu);assert.equal(copied,undefined);assert.equal(downloaded,undefined)
pressShare(302);assert(!shareMenu)
pressShare(400);pressShare(250)
assert(downloaded.startsWith('data:image/png'));assert.equal(copied,undefined)
downloaded=undefined
delete navigator.share
await shareResult('photo');assert(downloaded.startsWith('data:image/png'));assert.equal(copied,undefined)
await shareResult('message');assert(copied.includes(payload.url));assert(downloaded.startsWith('data:image/png'))
touch(40,350);assert.equal(phase,'end')
touch(120,400);assert.equal(phase,'play');assert.equal(runs+balls+outs+history.length,0)
assert.equal(strokes.length,0);assert.equal(cardFile,null)
resultView(13,6,2,'W','Wicket');next();frame(stamp+1500);snap('All-out')
assert(canShareResult());assert.equal(strokes.length,0)
assert.match(scoreLine(),/All out.*11 runs short/)
resultView(23,11,1,0,'Dot');next();frame(stamp+1500);snap('Loss')
assert.match(scoreLine(),/1 run short/)
runs=24;balls=10;assert.equal(scoreLine(),'2 balls to spare')
console.log("HUD, settings, over break, restart and result states OK")
})`)
run(Image,document,()=>{},{},assert,fs,{time:100,now(){return this.time}}).catch(e=>{console.error(e);process.exitCode=1})
