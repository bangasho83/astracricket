const assert=require('node:assert/strict')
const raw=require('node:fs').readFileSync('index.html','utf8')
const slice=(a,b)=>raw.slice(raw.indexOf(a),raw.indexOf(b))
const source=slice('const clamp','function poly')+slice('const runup','function action')
const tests=`
let seed=88
Math.random=()=> (seed=seed*16807%2147483647)/2147483647
// Check the blade at the extremes of bounce and lateral variation.
for(let speed=130;speed<=148;speed++)for(const b of [.566,.584])for(const x of [134,138]){
 delivery={...over(false).find(d=>d.best===4),speed,b,x}
 flight=96000/speed
 const p=incoming(flight+96)
 assert(Math.abs(p.y-(155-171*1.29*.399*264/555))<p.r,"Ball above or below blade at "+speed)
}
const seen=new Set(), outcomes=new Set()
for(let n=0;n<6;n++){
 const innings=over(false).concat(over(true))
 assert.equal(innings.length,12)
 for(delivery of innings){
  seen.add(delivery.name)
  flight=96000/delivery.speed
  assert(Math.abs(incoming(flight+96).x-delivery.x)<.001)
  assert.equal(incoming(0).x,release.x)
  tap=-10
  assert.equal(judge().out,delivery.best===1)
  const batterLimit=judge().time
  const land=bounceTime()
  assert(Math.abs(incoming(land).v-delivery.b)<1e-9)
  assert(incoming(land+1).v-incoming(land).v<incoming(land).v-incoming(land-1).v)
  shot=shots[delivery.best]
  tap=1-1/flight
  const early=judge()
  tap=1+1/flight
  assert(Math.abs(early.loft-judge().loft)<2)
  for(shot of shots){
   tap=1
   assert.equal(!!judge().miss,shot!==shots[delivery.best])
  }
  for(shot of shots)for(const delta of [-150,-115,-77,-45,-21,0,31,57,92,126,149]){
   tap=1+delta/flight
   const h=judge()
   if(shot===shots[delivery.best]&&!delta)assert(!h.miss)
   if(h.miss)continue
   assert(h.time>tap*flight)
   assert(h.time<batterLimit)
   const result=fieldFlight(h,incoming(h.time))
   assert.equal(result.hops,result.landings.length)
   if(result.points>=4){
    const last=result.path.at(-1)
    assert(Math.abs((last.x/61)**2+((last.y-9)/65)**2-1)<1e-8)
   }
   assert.equal(result.path.length,result.tracks.length)
   assert(result.path.every(p=>Number.isFinite(p.x+p.y+p.z)&&p.z>=0))
   if(result.points===6)assert.equal(result.hops,0)
   if(result.points===4)assert(result.hops>0)
   if(result.out)assert(result.owner>=0&&!result.hops)
   outcomes.add(result.label)
  }
 }
}
// A straight six must clear the rope through flight, only on a clean early hit.
shot=shots[1]
function straightResult(name,b,delta){
 delivery={name,b,speed:141,x:120,seam:0,swing:0,best:1}
 flight=96000/delivery.speed
 tap=1+delta/flight
 const hit=judge()
 return fieldFlight(hit,incoming(hit.time))
}
const lofted=straightResult('Seam',.794,-15)
assert.equal(lofted.points,6)
assert.equal(lofted.hops,0)
assert.equal(straightResult('Seam',.794,0).points,4)
assert.equal(straightResult('Yorker',.916,-15).points,4)
// Same delivery, different timing. The ball has to clear the rope on the full.
for(const d of [
 {name:'Outswing',best:0,speed:139,x:103,b:.815,swing:-10,seam:-2},
 {name:'Inswing',best:2,speed:143,x:135,b:.824,swing:10,seam:2},
 {name:'Slower ball',best:0,speed:110,x:103,b:.84,swing:6,seam:-3}
]){
 delivery=d;shot=shots[d.best];flight=96000/d.speed
 for(const delta of [-15,0,15]){
  tap=1+delta/flight
  const hit=judge(),result=fieldFlight(hit,incoming(hit.time))
  if(delta<0&&d.name!=='Slower ball'){
   assert.equal(hit.loft,23)
   assert.equal(result.points,6)
   assert.equal(result.hops,0)
  }else{
   assert(hit.loft<20)
   assert.equal(result.points,delta<0||d.best===2?4:1)
  }
 }
}
// Straddle the rope with two otherwise identical shots that land
// within the same time step. The first bounces just inside the field.
const boundary=v=>fieldFlight({velocity:v,loft:21,angle:Math.PI/2},{z:.8})
let low=29,high=39
for(let i=0;i<20;i++){
 const mid=(low+high)/2
 if(boundary(mid).points===6)high=mid
 else low=mid
}
assert.equal(boundary(low).points,4)
assert.equal(boundary(high).points,6)
assert.equal(boundary(low).path.length,boundary(high).path.length)
assert.equal(seen.size,7)
for(const event of ['DOT BALL','SINGLE','TWO','THREE','FOUR','SIX','CAUGHT'])assert(outcomes.has(event),event)
console.log([...seen],[...outcomes])
`
new Function('assert',source+tests)(assert)
