// Surface coordinates stay attached to each moving bone through foreshortening.
struct Patch {int kind=0; V a,b,right;};
Patch patch;
unsigned char atlas[1349][1166][4];
V ink(F x,F y){
 auto &c=atlas[clamp(int(y+.5),0,1348)][clamp(int(x+.5),0,1165)];
 return V{double(c[0]),double(c[1]),double(c[2])};
}
V paint(V C,V P,Patch p){
 if(!p.kind)return C;
 V axis=(p.b-p.a).unit(),r=ortho(p.right,axis),q=P-p.a;
 F h=q.dot(axis),x=q.dot(r),t=sat(h/(p.b-p.a).len());
 if(p.kind==1){
   if(C.x!=cloth.x)return C;
   F depth=q.dot(r.cross(axis));
   F u=x/(15.5+4.2*smooth(.35,.85,t));
   if(depth>4 && t>.12 && t<.98 && abs(u)<.89)
    return ink(426+u*34,240-98*t);
   return ink(142+sin(x*.09)*25,238-t*36);
 }
 if(p.kind==2 && C.x==hair.x){
   return ink(426+1.95*x,106-1.72*h);
 }
 if(p.kind==6)return ink(427+x*1.72,244-h*1.85);
 if(p.kind==3 || p.kind==4){
   F u=clamp(x/9.,-.86,.86);
   return p.kind==3?ink(411-2*t+u*15,246+83*t):ink(410+u*12,331+69*t);
 }
 if(p.kind==5 && C.x==cloth.x)
   return ink(147+clamp(x*2.7,-20.,20.),204+t*32)*.7+cloth*.3;
 return C;
}
