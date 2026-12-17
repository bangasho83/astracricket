let seedNum=57; Math.random=()=> (seedNum=seedNum*16807%2147483647)/2147483647;
const {createCanvas,Image}=require('@napi-rs/canvas'),fs=require('fs'),assert=require('node:assert/strict')
global.Path2D=require('@napi-rs/canvas').Path2D
const page=fs.readFileSync('index.html','utf8').split('<script>')[1].split('</script>')[0]
const game=createCanvas(720,1296)
game.getBoundingClientRect=()=>({width:390,height:702,left:0,top:71})
const document={querySelector:()=>game,createElement:()=>createCanvas(1,1)}
const run=new Function('Image','document','requestAnimationFrame','window','assert','fs','performance',page+`
return spritesReady.then(()=>{
assert(loaded)
const touch=(x,y)=>action({type:'pointerdown',clientX:x*390/240,clientY:71+y*702/432,preventDefault(){}})
touch(120,335)

function innings(order,name){
 for(const i of order){
  deck[balls]=over(false).find(d=>d.best===Math.abs(i));deliver()
  performance.time=start+runup+flight
  if(i>=0)touch(shots[i].x+35,shots[i].y+17)
  for(let n of [0,100,500,1600])frame(performance.time+n)
  assert.equal(phase,'result')
  if(play.points){
   const last=play.path[play.path.length-1],end=strokes[strokes.length-1]
   assert.equal(end.x,last.x);assert.equal(end.y,last.y)
  }
  assert.equal(strokes.length,history.filter(n=>Number(n)>0).length)
  if(finished())break
 }
 assert(finished())
 assert.equal(strokes.reduce((sum,p)=>sum+p.runs,0),runs)
 next();frame(stamp+2500)
 assert.equal(cardCanvas.width,1080);assert.equal(cardCanvas.height,1920)
 if(process.env.HUD_DIR){
  fs.writeFileSync(process.env.HUD_DIR+'/'+name+'.png',canvas.toBuffer('image/png'))
  fs.writeFileSync(process.env.HUD_DIR+'/'+name+'-share.png',cardCanvas.toBuffer('image/png'))
 }
 console.log(name,history.join(' '),runs,outs)
}
innings([0,1,2,3,4,1,2,0,1,2,3,4],'Victory')
assert(runs>=target)
touch(120,400)
assert.equal(strokes.length,0)
innings([2,3,0,-1,-1,-1,-1,-1,-1,-1,-1,-1],'Defeat')
assert(runs<target&&runs>0)
})`)
run(Image,document,()=>{},{},assert,fs,{time:100,now(){return this.time}}).catch(e=>{console.error(e);process.exitCode=1})
