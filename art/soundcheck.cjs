// Exercise the real frame, action and scoring code with a mono offline mixer.
const assert=require('node:assert/strict'),fs=require('fs')
const raw=fs.readFileSync('index.html','utf8')
const slice=(a,b)=>raw.slice(raw.indexOf(a),raw.indexOf(b))
const code=slice('const clamp','function poly')+slice('const runup','// Project the existing')+slice('function frame(time)',' const live=phase')+'}'
const setup=`
const document={},canvas={getBoundingClientRect:()=>({left:0,top:0,width:240,height:432})},loaded=true,cameraDelay=255
let onkeydown,clock=100,seed=932
Math.random=()=> (seed=seed*16807%2147483647)/2147483647
const performance={now:()=>clock},events=[],mixdown=new Float32Array(24000*16)
const window={AudioContext:class{
 state='running';get currentTime(){return (clock-100)/1000}
 createGain(){return {connect(){},gain:{setTargetAtTime(v){this.value=v}}}}
 createBuffer(c,n){const a=new Float32Array(n);return {getChannelData:()=>a,a}}
 createBufferSource(){return {
 playbackRate:{},connect(g){this.g=g},stop(){},
 start(t){
  const name=Object.keys(bank).find(k=>bank[k]===this.buffer)
  events.push(name)
  const a=this.buffer.a,scale=this.g.gain.value*bus.gain.value
  for(let i=Math.round(t*24000),j=0;i<mixdown.length&&(this.loop||j<a.length);i++,j+=this.playbackRate.value)
   mixdown[i]+=scale*a[Math.floor(j)%a.length]
 }
 }}
}}
`
const test=`
const press=(x,y)=>action({clientX:x,clientY:y,preventDefault(){}})
press(120,330)
assert.equal(events[0],'stands')
for(const [slot,timing] of [[1,0],[4,0],[1,null]]){
 const pre=events.length
 deck[balls]=over(false).find(d=>d.best===slot)
 deliver()
 const when=start+runup+flight
 let played=false
 while(phase!=='result'){
  if(clock>=when&&!played&&timing!==null){
   press(shots[slot].x+5,shots[slot].y+7);played=true
  }
  frame(clock);clock+=8
  assert(clock<16100)
 }
 const group=events.slice(pre)
 console.log(result,group.join(' '))
 const steps=group.filter(k=>k.startsWith('step'))
 assert.equal(steps.length,7);assert.equal(new Set(steps).size,6)
 assert(!group.includes('release')&&!group.includes('glove'))
 assert(group.includes(result==='FOUR'?'four':result==='SIX'?'six':'wicket'))
 assert(group.includes(timing===null?'stumps':slot===1?'straight':'slice'))
 clock+=1250
}
for(let i=0;i<mixdown.length;i++)mixdown[i]*=Math.min(1,(clock*24-i)/9000>0?Math.max(0,(clock*24-i-2400)/9000):0)
const peak=mixdown.reduce((p,v)=>Math.max(p,Math.abs(v)),0)
console.log('Peak',peak);assert(peak>0&&peak<1)
fs.writeFileSync('/tmp/cricket-mix.pcm',Buffer.from(mixdown.buffer,0,Math.min(mixdown.byteLength,Math.floor((clock-100)*24)*4)))
const caughtStart=events.length;play={out:true,miss:false,points:0,label:"CAUGHT"};settle();assert.deepEqual(events.slice(caughtStart),["wicket"])
deliver();press(191,60);press(120,200);press(120,275);assert(!sound&&bus.gain.value===0)
const before=events.length;cue('step0');assert.equal(events.length,before)
press(191,60);press(120,200);press(120,275);assert(sound&&bus.gain.value>0)
press(220,60);assert(paused&&bus.gain.value===0)
press(120,300);assert(!paused&&bus.gain.value>0)
document.hidden=true;document.onvisibilitychange();assert(paused&&bus.gain.value===0)
document.hidden=false;resumeMatch()
runs=target;phase='result'
const startWin=events.length
next();next()
assert.deepEqual(events.slice(startWin),['victory'])
assert(bank.victory.a.some(x=>Math.abs(x)>.05))
if(process.env.HUD_DIR)fs.writeFileSync(process.env.HUD_DIR+'/wicket.pcm',Buffer.from(bank.wicket.a.buffer))
if(process.env.HUD_DIR)fs.writeFileSync(process.env.HUD_DIR+'/victory.pcm',Buffer.from(bank.victory.a.buffer))
sound=false;syncSound();assert(!victorySource)
phase='result';next();assert.equal(events.length,startWin+1)
console.log("Victory, mute, resume and visibility OK")
`
new Function('assert','fs',setup+code+test)(assert,fs)
