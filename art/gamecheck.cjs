const {createCanvas,Image}=require('@napi-rs/canvas'),fs=require('fs'),assert=require('node:assert/strict')
global.Path2D=require('@napi-rs/canvas').Path2D
const page=fs.readFileSync('index.html','utf8').split('<script>')[1].split('</script>')[0]
const game=createCanvas(720,1296)
game.getBoundingClientRect=()=>({width:390,height:702,left:0,top:71})
const document={querySelector:()=>game,createElement:()=>createCanvas(1,1)}
const run=new Function('Image','document','requestAnimationFrame','window','assert','fs','performance',page+`
return spritesReady.then(()=>{
assert(loaded)
for(const name of ["straight","offdrive","legdrive","offcut","legcut","field"])for(const [x,y,w,h] of frames[name]){
 const pixels=sheets[name].getContext("2d").getImageData(x/2,y/2,w/2,h/2).data
 let opaque=0
 for(let i=3;i<pixels.length;i+=4)if(pixels[i]>200)opaque++
 assert(opaque>5000,"Missing batsman pixels")
}
assert.equal(drivePose(96,offKeys),4)
assert.deepEqual(offKeys.filter(([at])=>at<550).map(([,pose])=>pose),[0,1,2,3,4,5,6,7,8,9,10,11])
assert.equal(drivePose(95,offKeys),3)
assert.equal(drivePose(96),9)
assert.equal(drivePose(95,cutKeys),7)
assert.equal(drivePose(96,cutKeys),8)
assert.equal(drivePose(128,cutKeys),9)
assert.deepEqual(cutKeys.slice(0,16).map(k=>k[1]),Array.from({length:16},(_,i)=>i))
assert.equal(drivePose(95,legKeys),7)
assert.equal(drivePose(96,legKeys),8)
assert.equal(drivePose(128,legKeys),9)
assert.deepEqual(legKeys.slice(0,15).map(k=>k[1]),Array.from({length:15},(_,i)=>i))
assert(Math.abs(creaseX+(233-166)*scaleKit*264/555-135)<1)
assert.equal(drivePose(95,pullKeys),7)
assert.equal(drivePose(96,pullKeys),8)
assert.deepEqual(pullKeys.slice(0,16).map(k=>k[1]),Array.from({length:16},(_,i)=>i))
assert.equal(pitchView({v:1,ground:159,y:142}).ground,164.5)
const drawSprite=sprite
let last
sprite=(...args)=>{last=args}
for(const option of shots){
 shot=option
 striker(0);assert.deepEqual(last,["straight",4,122,160.5,.405])
 for(const time of [-1000,-1,1001]){
  striker(time)
  assert.deepEqual(last,['straight',2,122,160.5,.405])
 }
}
for(const option of shots){
 shot=option
 striker(0);assert.deepEqual(last,["straight",4,122,160.5,.405])
 for(let t=0;t<1000;t++){
  striker(t)
  assert.deepEqual(last.slice(2),[122,160.5,.405])
 }
}
for(const ms of [-800,0,600]){
 const people=[]
 sprite=(...args)=>people.push(args)
 nearPlayers(ms,0,true)
 assert.deepEqual(people[0].slice(2),[190,281.5,.46])
}
// Check all close catching poses against the scoreboard and each other.
function fieldBounds(i,x,y,s){
 const [u,v,w,h,ox,oy]=frames.field[i]
 const data=sheets.field.getContext("2d").getImageData(u/2,v/2,w/2,h/2).data
 let left=w,right=0,top=h
 for(let k=3;k<data.length;k+=4)if(data[k]>128){
  const col=(k>>2)%(w/2),row=Math.floor((k>>2)/(w/2))
  left=Math.min(left,2*col);right=Math.max(right,2*col+2);top=Math.min(top,2*row)
 }
 const unit=s*264/555
 return {left:x+(ox+left)*unit,right:x+(ox+right)*unit,top:y+(oy+top)*unit}
}
assert(slipY<keeperY&&slipScale<keeperScale)
for(let i=0;i<4;i++){
 const slip=fieldBounds(i+4,slipX,slipY,slipScale)
 const keeper=fieldBounds(i,keeperX,keeperY,keeperScale)
 assert(Math.min(slip.top,keeper.top)>79)
 assert(slip.right+5<keeper.left)
}
sprite=drawSprite
for(let offset=0;offset<17;offset++){
 const poses=new Set()
 for(let t=offset;t<350;t+=1000/60)poses.add(drivePose(t,offKeys))
 assert.equal(poses.size,12)
 const pull=new Set()
 for(let t=offset;t<96+cameraDelay;t+=1000/60)pull.add(drivePose(t,pullKeys))
 for(let i=6;i<=15;i++)assert(pull.has(i),"Skipped pull pose "+i)
 const leg=new Set()
 for(let t=offset;t<350;t+=1000/60)leg.add(drivePose(t,legKeys))
 for(let i=6;i<=14;i++)assert(leg.has(i),"Skipped leg drive pose "+i)
}
let out=n=>fs.writeFileSync('/tmp/cut'+n+'.png',canvas.toBuffer('image/png'))
frame(1);out('Ready')
const touch=(x,y)=>action({type:'pointerdown',clientX:x*390/240,clientY:71+y*702/432,preventDefault(){}})
touch(120,335)
// Exercise a full untapped delivery, including the result and next ball.
const drawStriker=striker
let checked=0
striker=(swing)=>{
 assert(swing<0,"Unrequested shot")
 sprite=(...args)=>{assert.deepEqual(args,["straight",2,122,160.5,.405]);checked++;drawSprite(...args)}
 drawStriker(swing)
 sprite=drawSprite
}
const leaveStart=start+runup
for(const t of [-1440,-400,0,flight*.2,flight*.85,flight,flight+200,flight+620])frame(leaveStart+t)
assert.equal(checked,8)
assert.equal(phase,"result")
assert(play.miss)
next()
frame(start+runup)
assert.equal(checked,9)
striker=drawStriker
balls=outs=runs=0;history=[]
console.log("Untapped delivery and reset OK")
for(let i=0;i<5;i++){
 deck[0]=over(false).find(d=>d.best===i);deliver()
 const releaseTime=start+runup
 for(let n=-1440;n<flight;n+=180)frame(releaseTime+n)
 performance.time=releaseTime+flight
 touch(shots[i].x+35,shots[i].y+17)
 assert.equal(shot,shots[i])
 for(let n of [0,50,75,97,149,200,240,300,500,800,1200,1600]){
  frame(performance.time+n)
  if(i===0&&n<350)out("Off"+n)
  if(i===1&&[0,97,240].includes(n))out(n)
 }
 assert(!play.miss);assert.equal(phase,'result');balls=0
}
for(let i=0;i<shots.length;i++){
 deck[0]=over(false).find(d=>d.best===1);deliver();shot=shots[i];tap=.4
 for(let ms=0;ms<1800;ms+=64)frame(start+runup+ms)
 balls=0
}
console.log('All shot inputs and hit/miss cycles OK')
})`)
run(Image,document,()=>{},{},assert,fs,{time:100,now(){return this.time}}).catch(e=>{console.error(e);process.exitCode=1})
