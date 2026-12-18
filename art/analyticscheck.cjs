// Exercise the actual game with a fake clock, observer and local-only GA4 sink.
// Optional: node art/analyticscheck.cjs path/to/older/index.html --benchmark
const {createCanvas,Image,Path2D}=require('@napi-rs/canvas')
const fs=require('node:fs'),assert=require('node:assert/strict')
const html=fs.readFileSync(process.argv[2]||'index.html','utf8')
const game=html.split('<script>')[1].split('</script>')[0]
const benchmark=process.argv.includes('--benchmark')
const canvas=createCanvas(720,1296)
canvas.getBoundingClientRect=()=>({width:240,height:432,left:0,top:0})
const document={querySelector:()=>canvas,createElement:()=>createCanvas(1,1),hidden:false}
const tasks=new Map(),received=[]
let clock=100,serial=0,observer,hide,seed=57
const seeded=Object.create(Math)
seeded.random=()=> (seed=seed*16807%2147483647)/2147483647
const window={
 navigator:{canShare:()=>true,share:async()=>{}},
 crypto:{randomUUID:()=>String(++serial)},
 setTimeout(fn,ms){tasks.set(++serial,{at:clock+ms,fn});return serial},
 clearTimeout(id){tasks.delete(id)},
 requestAnimationFrame(fn){window.setTimeout(fn,16)},
 IntersectionObserver:class{constructor(fn){observer=fn}observe(){observer([{isIntersecting:true,intersectionRatio:1}])}},
 addEventListener(type,fn){if(type==='pagehide')hide=fn},
 gtag(command,name,data){received.push({command,name,...data})}
}
function advance(time){
 assert(time>=clock)
 while(true){
  const next=[...tasks].filter(([,v])=>v.at<=time).sort((a,b)=>a[1].at-b[1].at)[0]
  if(!next)break
  tasks.delete(next[0]);clock=next[1].at;next[1].fn()
 }
 clock=time
}
function report(times){
 const ms=times.sort((a,b)=>a-b)
 return {n:ms.length,median_ms:ms[Math.floor(ms.length*.5)],p95_ms:ms[Math.floor(ms.length*.95)]}
}
async function exercise(){
 await spritesReady
 const events=name=>received.filter(e=>e.name===name)
 const frames=[],inputs=[]
 const press=(x,y)=>action({clientX:x,clientY:y,preventDefault(){}})
 const tick=at=>{advance(at);const t=real.now();frame(at);frames.push(real.now()-t)}
 advance(time.now())
 press(120,334)
 if(!benchmark){
  assert.equal(events('game_loaded').length,1)
  advance(start+600)
  document.hidden=true;document.onvisibilitychange();hide()
  advance(time.now()+1600)
  assert.equal(events('game_abandon_signal').length,1)
  assert.equal(events('sponsor_impression').length,0)
  document.hidden=false;document.onvisibilitychange();press(120,300)
  press(191,60);press(100,160);press(100,160);press(100,270)
  observer([{isIntersecting:false,intersectionRatio:.2}])
  advance(time.now()+50)
  observer([{isIntersecting:true,intersectionRatio:1}])
 }
 function match(order){
  for(const i of order){
   delivery=over(false).find(d=>d.best===Math.abs(i))
   flight=96000/delivery.speed
   const contact=start+runup+flight
   tick(start+1150)
   const before=received.length
   for(let n=0;n<flight;n+=benchmark?60:300)tick(start+runup+n)
   advance(contact)
   if(i>=0){
    const t=real.now();press(shots[i].x+35,shots[i].y+16);inputs.push(real.now()-t)
   }
   assert.equal(received.length,before)
   tick(contact+100);tick(contact+500);tick(contact+1600)
   assert.equal(phase,'result')
   if(!benchmark)Analytics.notify('result')
   advance(time.now()+1080)
   next()
   if(finished())break
  }
  advance(time.now())
  assert.equal(phase,'end')
 }
 match([0,1,2,3,4,1,2,0,1,2,3,4])
 assert(runs>=target)
 if(!benchmark){
  cardFile={type:'image/png'}
  press(180,400);canvas.onclick();press(100,155);canvas.onclick()
  await Promise.resolve();advance(time.now())
  assert.equal(events('share')[0].link_included,0)
  window.navigator.share=async()=>{throw {name:'AbortError'}}
  await shareResult('message');advance(time.now())
  assert.equal(events('share').length,1)
 }
 press(120,400)
 match([2,3,0,-1,-1,-1,-1,-1,-1,-1,-1,-1])
 assert(runs<target)
 console.log({frames:report(frames),input:report(inputs),events:received.length})
 if(benchmark)return
 const counts=Object.fromEntries([...new Set(received.map(e=>e.name))].map(k=>[k,events(k).length]))
 console.log(counts)
 assert.equal(Object.keys(counts).length,15)
 for(const [k,v] of Object.entries({game_start:2,game_complete:2,game_replay:1,game_win:1,game_loss:1,wicket_lost:3,settings_change:2,share_option_select:2}))assert.equal(counts[k],v,k)
 for(const e of received){
  assert.equal(e.command,'event');assert.equal(e.send_to,'G-7M8XD34G1W')
  assert(Object.keys(e).length-2<=25)
  assert(!JSON.stringify(e).includes('unknown'))
 }
 for(const e of events('game_complete')){
  const results=events('ball_result').filter(b=>b.match_id===e.match_id)
  assert.equal(results.length,e.balls_played)
  assert.equal(results.reduce((sum,b)=>sum+b.runs,0),e.score)
  assert.equal(new Set(results.map(b=>b.ball_number)).size,results.length)
 }
 assert.equal(events('sponsor_impression').filter(e=>e.placement==='pitch_boards').length,4)
 assert.equal(events('sponsor_impression').filter(e=>e.placement==='speed_display').length,counts.ball_result)
 assert.equal(events('sponsor_impression').filter(e=>e.placement==='wicket_popup').length,3)
 assert.equal(events('ball_result').filter(e=>e.shot_type==='none').length,3)
 assert(events('ball_result').some(e=>e.shot_type==='straight_drive'))
 const before=received.length
 window.astraAnalyticsEnabled=false;press(120,400);advance(time.now()+1200)
 assert.equal(received.length,before)
 window.gtag=()=>{throw Error('blocked')};window.astraAnalyticsEnabled=true
 Analytics.notify('setting','sound',false);advance(time.now())
 assert.equal(phase,'play')
}
const context={Image,Path2D,document,window,assert,advance,received,benchmark,report,hide:()=>hide(),observer:x=>observer(x),real:performance,time:{now:()=>clock},Math:seeded,requestAnimationFrame:()=>{}}
const run=new Function(...Object.keys(context),'const performance=time;\n'+game+'\nreturn ('+exercise.toString()+')()')
run(...Object.values(context)).catch(e=>{console.error(e);process.exitCode=1})
