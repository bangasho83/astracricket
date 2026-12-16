// Small orthographic mesh renderer. World coordinates in cm, Y up, Z towards camera.
#include <bits/stdc++.h>
using namespace std;
using F=double;
const F pi=M_PI;
struct V{
 F x=0,y=0,z=0;
 V operator+(V a)const{return{x+a.x,y+a.y,z+a.z};}
 V operator-(V a)const{return{x-a.x,y-a.y,z-a.z};}
 V operator*(F a)const{return{x*a,y*a,z*a};}
 F dot(V a)const{return x*a.x+y*a.y+z*a.z;}
 V cross(V b)const{return{y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
 F len()const{return sqrt(dot(*this));}
 V unit()const{return *this*(1/max(1e-9,len()));}
};
V X{1},Y{0,1},Z{0,0,1};
V mix(V a,V b,F t){return a+(b-a)*t;}
F sat(F a){return clamp(a,0.,1.);}
F smooth(F a,F b,F x){auto t=sat((x-a)/(b-a));return t*t*(3-2*t);}
struct Vertex{V p,n;};

V white{252,249,236},cloth{240,238,227},leather{255,253,243},shadow{177,182,187},navy{15,33,62},blue{21,53,99},teal{12,85,80},red{193,29,32},gold{255,180,47},skin{171,93,55},hair{43,26,22},wood{248,197,132},black{20,24,29};
V ortho(V u,V d){V a=u-d*u.dot(d);if(a.len()<.001)a=d.cross(fabs(d.x)<.7?X:Y);return a.unit();}
#include "paint.h"
struct Triangle{Vertex a,b,c;V color;Patch surface=patch;};
vector<Triangle> scene;
struct Ring{F t,r,w=1;};
// Swept profiles with smooth normals, soft cloth folds and elliptical cross sections.
void loft(V a,V b,V color,vector<Ring> rings,V across=X,F wrinkle=0,int N=18){
 V d=(b-a).unit(),u=ortho(across,d),v=d.cross(u);
 int m=rings.size();vector<Vertex> pts(m*N);
 auto at=[&](int j,int i)->Vertex&{return pts[j*N+(i+N)%N];};
 for(int j=0;j<m;j++){
  auto [t,r,w]=rings[j];
  for(int i=0;i<N;i++){
   F f=2*pi*i/N,k=wrinkle*sin(5*f+t*5)*.43+wrinkle*sin(3*f-6*t)*.31;
   at(j,i).p=mix(a,b,t)+(u*cos(f)+v*(sin(f)*w))*(r+k)+d*(wrinkle*sin(2*f+3*t)*1.35);
  }
 }
 for(int j=0;j<m;j++)for(int i=0;i<N;i++){
  auto tangent=at(j,i+1).p-at(j,i-1).p;
  at(j,i).n=tangent.cross(at(min(j+1,m-1),i).p-at(max(0,j-1),i).p).unit();
 }
 for(int j=1;j<m;j++)for(int i=0;i<N;i++){
  auto A=at(j-1,i),B=at(j-1,i+1),C=at(j,i),D=at(j,i+1);
  scene.push_back({A,B,C,color});scene.push_back({B,D,C,color});
 }
}
void rod(V a,V b,F r,V color,F tip=0,int n=12){
 if(!tip)tip=r;
 loft(a,b,color,{{0,.001},{0,r},{1,tip},{1,.001}},X,0,n);
}
void egg(V p,F w,F h,F dep,V color,V up=Y,V across=X){
 vector<Ring> rings;
 for(int i=0;i<=9;i++){F t=i*pi/9;rings.push_back({.5-.5*cos(t),.001+w*sin(t),dep/w});}
 loft(p-up*h,p+up*h,color,rings,across,0,18);
}
V joint(V a,V b,V pole,F upper,F lower){
 V d=(b-a).unit();F l=max(.001,(b-a).len());
 F x=clamp((upper*upper-lower*lower+l*l)/(2*l),0.,l);
 return a+d*x+ortho(pole,d)*sqrt(max(.16,upper*upper-x*x));
}
// Local jersey coordinates follow shoulder rotation and torso pitch.
V shirtOrigin,shirtRight,shirtUp,shirtBack;
int jersey=0;
bool number(V P){
 V q=P-shirtOrigin;
 F x=q.dot(shirtRight),y=-q.dot(shirtUp);
 if(q.dot(shirtBack)<5||abs(x)>10||y<0||y>14)return false;
 int digit=x<0?jersey/10:jersey%10;
 x+=x<0?5:-5;
 if(abs(x)>4)return false;
 if(digit==1)return abs(x)<1.45||(x<0&&y>0&&y<3.2);
 if(digit==7)return y<2.5||abs(x-3+y*.38)<1.4;
 return (abs(x)>1.6||y<2.5||y>11.5||(digit==8&&abs(y-7)<1.15))&&abs(x)+abs(y-7)<10.15;
}
const V eye=V{0,.235,.972}.unit(),sun=V{-.54,.87,.5}.unit();
struct Camera{
 V d,u,v;int w,h;F scale,cy;
 vector<float>depth;
 Camera(V dir,int W,int H,F S,F C):d(dir),u(ortho(X,d)),v(u.cross(d)),w(W),h(H),scale(S),cy(C),depth(W*H,-1e4){}
 V project(V p){return {w*.5+p.dot(u)*scale,cy+p.dot(v)*scale,p.dot(d)};}
 template<class Func>void draw(Func cb){
 for(auto &t:scene){
 V a=project(t.a.p),b=project(t.b.p),c=project(t.c.p);
 int x0=max(0,(int)ceil(min({a.x,b.x,c.x}))),x1=min(w-1,(int)floor(max({a.x,b.x,c.x})));
 int y0=max(0,(int)ceil(min({a.y,b.y,c.y}))),y1=min(h-1,(int)floor(max({a.y,b.y,c.y})));
 V B=b-a,C=c-a;F det=B.x*C.y-B.y*C.x;if(abs(det)<1e-8)continue;
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
 F s=((x-a.x)*C.y-(y-a.y)*C.x)/det,r=((y-a.y)*B.x-(x-a.x)*B.y)/det;
 if(s<0||r<0||s+r>1)continue;
 F z=a.z+B.z*s+C.z*r;int i=y*w+x;
 if(z<=depth[i])continue;
 depth[i]=z;cb(i,t,s,r);
 }
 }
 }
};
void render(string name,int W,int H,F scale,int aa){
 int w=W*aa,h=H*aa;
 Camera cam(eye,w,h,scale*aa,h-24*scale*aa),light(sun,850,850,2.5,560);
 light.draw([](int,Triangle&,F,F){});
 struct Sample{V color,p,n;bool fabric;};
 vector<Sample> buf(w*h);
 cam.draw([&](int i,Triangle &t,F s,F r){
 auto n=(t.a.n*(1-s-r)+t.b.n*s+t.c.n*r).unit();
 V pt=t.a.p*(1-s-r)+t.b.p*s+t.c.p*r; buf[i]={paint(t.color,pt,t.surface),pt,n,t.color.x==cloth.x||t.color.x==white.x};
 });
 ofstream out(name,ios::binary);
 for(int j=0;j<H;j++)for(int k=0;k<W;k++){
 V sum;int count=0;
 for(int l=0;l<aa;l++)for(int m=0;m<aa;m++){
 int x=k*aa+m,y=j*aa+l,i=y*w+x;
 if(cam.depth[i]<-9000)continue;
 auto [C,P,N,fabric]=buf[i];V q=light.project(P+N*.55);
 
 F shade=0;
 for(int dy=-2;dy<=2;dy++)for(int dx=-2;dx<=2;dx++){
 int a=round(q.x)+dx,b=round(q.y)+dy;
 shade+=a>=0&&b>=0&&a<850&&b<850&&light.depth[b*850+a]>q.z+.8;
 }
 F occlusion=0;
 for(int t=0;t<20;t++){
 F dist=(1+t*.61)*scale*aa;
 int xx=x+round(cos(t*2.4)*dist),yy=y+round(sin(t*2.4)*dist);
 if(xx<0||yy<0||xx>=w||yy>=h||cam.depth[yy*w+xx]<-9000)continue;
 V delta=buf[yy*w+xx].p-P;
 occlusion+=max(0.,delta.unit().dot(N)-.04)*sat(1-delta.len()/22);
 }
 F ao=1-min(.52,occlusion*.062);
 F lambert=max(0.,sun.dot(N))*(1-shade*.04);
 F spec=pow(max(0.,N.dot((eye+sun).unit())),26)*(1-shade*.04);
 F rim=pow(1-sat(N.dot(eye)),3);
 if(jersey==18){
 // Match the other players' daylight palette before packing the sprite pages.
 F edge=0;
 for(int offset:{-1,1,-w,w}){
   F depth=cam.depth[i+offset*aa];
   edge=max(edge,depth<-9000?1.:.38*sat((cam.depth[i]-depth-7.)/13.));
 }
 F lum=(.90+.066*N.y+.169*lambert-.095*shade*.04)*ao;
 V rgb=C*lum+V{1,.96,.89}*(spec*28+rim*8);
 F y=rgb.dot({.25,.65,.10});
 F kit=fabric?smooth(68,144,y):0;
 F light=94+150*sat((y-77)/177)-N.x*11;
 F cool=sat((255-light)/92);
 V daylight={light-13*cool,light-4*cool,light+11*cool};
 sum=sum+mix(rgb,daylight,kit)*(1-.46*edge);
 count++;continue;
 }
 F lum=(.633+.122*N.y+.46*lambert)*ao;
 V rgb={C.x*(lum+.054*lambert-.055),C.y*lum,C.z*(lum+.107-.09*lambert)};
 sum=sum+rgb+V{1,1,1}*(spec*(C.x<50?105:22)+rim*13);
 count++;
 }
 sum=sum*(1./max(count,1));
 for(auto a:{sum.x,sum.y,sum.z,255.*count/(aa*aa)})out.put((unsigned char)clamp(a,0.,255.));
 }
}
void head(V p,V forward,int kind){
 V f=forward.unit(),r=Y.cross(f).unit(),up=f.cross(r);
 auto h=[&](F x,F y,F z){return p+r*x+up*y+f*z;};
 loft(h(0,-11,0),h(0,12,0),skin,{{0,.1},{.05,5,1.34},{.23,7.4,1.26},{.57,8.6,1.19},{.83,7.4,1.15},{1,.1}},r);
 for(int d:{-1,1}){
  egg(h(8*d,0,-.3),1.4,2.7,1.6,skin,up,r);
  egg(h(3*d,.3,9.35),1.55,.53,.42,black,up,r);
  rod(h(1*d,1.5,9.8),h(5*d,2,8.25),.68,hair);
 }
 egg(h(0,-2,9.4),1.54,2.36,1.65,skin,up,r);
 egg(h(0,-7,3.6),6.55,4.21,6.3,hair,up,r);
 rod(h(-2,-5.75,9.9),h(2,-5.75,9.9),.42,skin);
 egg(h(0,4,-2.4),9,9.8,9.15,hair,up,r);
 if(kind==0){
 if(jersey==18){
 egg(h(0,4,-1.8),10.1,11.6,10.7,hair,up,r);
 for(int i=0;i<15;i++){
 F f=i*2.4;
 egg(h(8.4*cos(f),5+2*sin(3*f),8.9*sin(f)-1.9),2.1,5.9,2.4,hair,up,r);
 }
 }
 return;
 }
 V col=kind==1?navy:kind==2?white:teal;
 loft(h(0,2,0),h(0,15,0),col,{{0,.01},{.01,10.7,1.19},{.19,11,1.19},{.52,10.2,1.16},{.79,8.1,1.14},{.94,5.5,1.12},{1,.01}},r);
 if(kind==2){
 egg(h(0,2,0),18,1.3,18,white,up,r);
 rod(h(0,3,0),h(0,6,0),11,blue,10.6);return;
 }
 egg(h(0,2.3,10),9.2,.91,6.9,col,up,r);
 egg(h(0,7,12),1.87,2.25,.53,gold,up,r);
 if(kind!=1)return;
 for(int d:{-1,1}){
 egg(h(d*9.5,-1,0),2,6.5,6,navy,up,r);
 egg(h(d*11.52,1,2),.63,.96,.96,shadow,up,r);
 rod(h(d*11,-1,0),h(d*9,-10,9),.6,black);
 rod(h(d*9,1.8,13),h(d*8,-10,12),.45,black);
 }
 for(F y:{-4.,-9.}){
 auto wire=[&](F t){return h(11.3*sin(t),y+2*(1-cos(t)),15.7*cos(t));};
 for(int i=-8;i<8;i++)rod(wire(i*.18),wire((i+1)*.18),.53,black);
 }
}
void torso(V hip,V shoulders,V side,V face,int kind){
 V u=(shoulders-hip).unit(),f=side.cross(u).unit();
 if(f.dot(face)<0)f=f*-1;
 loft(hip-u*5,shoulders+u*5,cloth,{{0,.1},{.035,16,.77},{.12,15,.73},{.155,16.1,.79},{.183,15.4,.77},{.25,16,.77},{.3,15,.75},{.37,15.8,.77},{.43,15.3,.76},{.59,17,.75},{.74,19.2,.7},{.87,21,.55},{.945,18,.49},{1,7,1.09}},side,.87,32);
 V base=shoulders+u*1.5;
 rod(base,base+u*11,6.1,skin,5.6);
 rod(base,base+u*4,8.2,white,7.5);
 rod(base+u*3,base+u*4,7.8,kind==2?navy:teal,7.7);
 for(int d:{-1,1})rod(base+u*3+side*(5*d)+f*4,base-u*5+side*d*2+f*11,2.5,white,.5);
 egg(shoulders-u*10+side*8+f*11.5,2.8,3.2,1.3,teal,u,side);
 egg(shoulders-u*10+side*8+f*12.8,1.25,1.4,.65,gold,u,side);
}
void leg(V hip,V knee,V ankle,V dir,bool pads,bool ump=false,F pitch=0){
 V cloth1=ump?V{31,39,54}:cloth;
 V a=(knee-hip).unit(),b=(ankle-knee).unit(),r=Y.cross(dir).unit();
 if(jersey==18)patch={3,hip,knee,X};
 loft(hip-a*3,knee+a*4,cloth1,{{0,.1},{.07,8.3},{.2,9.6},{.45,9.3},{.66,8.6},{.82,8},{.88,8.4},{.95,7.7},{1,2}},r,.58);
 if(jersey==18)patch={4,knee,ankle,X};
 loft(knee-b*5,ankle+b*3,cloth1,{{0,3},{.06,7.9},{.14,8.5},{.22,7.65},{.4,8},{.65,6.8},{.84,6.35},{.91,7.3},{.95,6.9},{1,5}},r,.63);
 patch={};
 V sole=Y*cos(pitch)+dir*sin(pitch);
 dir=dir*cos(pitch)-Y*sin(pitch);
 V toe=ankle+dir*15-sole*4,heel=ankle-dir*3-sole*3;
 egg(ankle+dir*4-sole*6,5.6,1.65,13.35,ump?black:V{35,57,46},sole,r);
 if(jersey==18)for(int k:{-5,0,8,13})for(int j:{-1,1})egg(ankle+dir*k-sole*7.45+r*(j*2.75),.93,.86,1.16,shadow,sole,r);
 egg(ankle+dir*4-sole*4,5.7,2.6,13.2,ump?black:white,sole,r);
 egg(ankle+dir*1.6-sole*1.7,5.53,4.9,9.5,ump?black:leather,sole,r);
 for(int i=0;i<3&&!ump;i++)for(int d:{-1,1})
 rod(heel+dir*(6+i*2.35)+r*(d*5.36)+sole*3,heel+dir*(9+i*2.35)+r*(d*5.19)-sole*.8,.65,i==2?red:navy);
 if(!pads)return;
 V P=knee+dir*6,Q=ankle+dir*6;
 loft(P-b*7,Q,leather,{{0,.1},{.035,7.7,.57},{.2,8.3,.54},{.41,8,.53},{.87,7,.48},{.99,6.9,.62},{1,.1}},r);
 for(int i=-3;i<=3;i++){
 V e=r*(i*2.13)+dir*(4-i*i*.24);
 rod(P+e,Q+e*.92,1.36,white,1.2);
 }
 for(F t:{.03,.21,.86})rod(mix(P,Q,t)-b*.85,mix(P,Q,t)+b*.85,8.2-t,shadow);
 egg(P+dir*4-b*2,3.1,1.77,1.4,blue,b,r);
}
void arm(V s,V e,V w,bool full=false){
 V u=(e-s).unit(),v=(w-e).unit();
 egg(e,5.28,5.21,5.21,skin);
 rod(s,e,6.2,skin,5);
 loft(e-v*2,w,full?cloth:skin,{{0,4.56},{.22,5.37},{.46,4.9},{.83,3.66},{1,3.42}},X,full?.45:0);
 loft(s-u*6,mix(s,e,full?1:.74),cloth,{{0,.1},{.09,5.8},{.22,8.1},{.46,8.4},{.71,7.8},{.91,7.5},{1,7.86}},X,.49);
 V rim=mix(s,e,full?1:.74);
 rod(rim-u*2,rim-u*.7,7.95,teal);
 if(!full)rod(w-v*7,w,4.4,white,4.1);
}
void glove(V p,V axis,V across){
 V u=axis.unit(),v=ortho(across,u),n=v.cross(u);
 egg(p,6.15,6.25,5.2,navy,u,v);
 for(int i=-2;i<=2;i++){
 V q=p+v*(i*2.23)+n*(3.4-.4*i*i);
 rod(q-u*4.7,q+u*4.7,1.57,leather);
 rod(q-u*1.5,q-u*.8,1.65,shadow);
 }
 egg(p-n*2,5.8,5.2,3.5,leather,u,v);
 rod(p-u*5,p-u*3.9,5.55,red);
}
void bat(V grip,V d){
 V u=d.unit(),r=ortho(X,u); if(fabs(u.x)>.75)r=ortho(Y,u);
 V n=r.cross(u);if(n.z<0)n=n*-1;
 rod(grip-u*15,grip+u*18,1.9,navy);
 V A=grip+u*13,B=grip+u*71;
 loft(A,B,wood,{{0,1.9},{.055,5.55,.36},{.56,5.78,.42},{.95,5.63,.37},{.999,5.4,.37},{1,.05}},r);
 for(int i=0;i<2;i++)rod(A+u*(6+10*i)+n*2-r*5,A+u*(6+10*i)+n*2+r*5,1.,red);
 loft(A+u*6,A+u*16,red,{{0,5.65,.407},{.67,5.75,.41},{1,.1}},r);
 rod(A+u*10+n*2.42-r*3,A+u*8+n*2.42+r*3,.65,white);
}
struct Pose{V g,d;};
Pose interpolate(Pose a,Pose b,F t){return {mix(a.g,b.g,t),mix(a.d,b.d,t).unit()};}
void batter(int shot,F t){
 // -2: guard, -1: pickup, 0: top of lift. Positive time is ms after tap.
 bool cut=shot>=3;F flank=cut?(shot==3?-1:1):shot-1;
 F load=smooth(-2,0,t)*(1-smooth(510,965,t)),step=smooth(0,92,t)*(1-smooth(525,902,t)),drive=cut?0:step,back=cut?step:0;
 F finish=smooth(98,300,t)*(1-smooth(478,855,t));
 V hip{9+load*3-drive*11,87+load*2-drive*3+finish*3,-3-load*3+drive*17-back*9};
 V shoulders=hip+V{-21+finish*6-drive*7,49-drive*2+finish*4,4+drive*7};
 // Open the hips to the leg side and bring the front shoulder over the ball.
 F open=step*max(0.,flank);
 shoulders.x+=open*7;
 F twist=.24+.14*load+.32*step+.49*open+(.58+flank*.26)*finish;
 V side{sin(twist),0,cos(twist)},face{-cos(twist),0,sin(twist)};
 for(int j:{-1,1}){
 V ankle=j<0?V{9+load*4+back*4,8+drive*3,-24-load*6-back*12}:V{0-drive*(24-flank*7)-back*4,8+sin(step*pi)*6,19+drive*33};
 V root=hip+side*(j*8.6);
 V knee=joint(root,ankle,V{-1,0,j*.34},45,44);
 leg(root,knee,ankle,V{-.94,0,j>0?.48+.32*drive:.17}.unit(),true);
 }
 torso(hip,shoulders,side,face,1);
 V neck=shoulders+V{-6,14,4};rod(shoulders,neck,6,skin);
 head(neck+Y*3,V{-.38+flank*finish*.4,-.02-step*.15,1},1);
 Pose guard{{-23,70,6},{-.25,-.97,-.05}},ready{{-31,100,-2},{-.38,.86,-.4}};
 Pose p=interpolate(guard,{{-33,87,-5},{-.57,-.27,-.78}},smooth(-2,-1,t));
 if(t>-1)p=interpolate({{-33,87,-5},{-.57,-.27,-.78}},ready,smooth(-1,0,t));
 const Pose strikes[]={
  {{-38,100,45},{-.59,-.76,.29}},
  {{-29,101,48},{.03,-.86,.51}},
  {{-15,102,48},{.45,-.79,.42}},
  {{-36,95,44},{-.94,-.04,.34}},
  {{-23,98,48},{.67,-.08,.74}}
 };
 Pose hit=strikes[shot];
 Pose pass=cut?Pose{{-38+flank*9,110,47},{-.78+flank*.22,.17,.69+flank*.25}}:Pose{{-32+flank*12,114,69},{.17+flank*.35,-.37,.92}};
 if(shot==4)pass={{2,105,53},{.92,.19,.36}};
 if(shot==2)pass={{-7,118,59},{.76,-.18,.62}};
 Pose end=cut?(flank<0?Pose{{-40,133,43},{-.6,.78,.22}}:Pose{{25,133,43},{.95,.25,-.18}}):Pose{{13+flank*10,150,47},{.34+.26*flank,.89,-.23}};
 if(t>=0)p=interpolate(ready,hit,pow(sat(t/96),1.54));
 if(t>=96)p=interpolate(hit,pass,1-pow(1-sat((t-96)/80),1.7));
 if(t>=176)p=interpolate(pass,end,smooth(176,343,t));
 if(t>=450)p=interpolate(end,{{-28,102,42},{-.43,-.39,.81}},smooth(450,745,t));
 if(t>=745)p=interpolate({{-28,102,42},{-.43,-.39,.81}},guard,smooth(745,965,t));
 V d=p.d.unit();bat(p.g,d);
 for(int j:{-1,1}){
 V s=shoulders+side*(17*j)-Y*3;
 V hand=p.g-d*(6.3*j);
 V elbow=joint(s,hand,{j>0?.7:-.42,-1,j>0?.9:-.7},31,31);
 arm(s,elbow,hand);glove(hand,d,d.cross(ortho(Z,d)));
 }
}
// Cubic pose curves use milliseconds relative to the instant the fingers open.
struct Key { F t; V p; };
V curve(F t,initializer_list<Key> keys){
 auto first=keys.begin(),last=keys.end()-1;
 if(t<=first->t)return first->p;
 if(t>=last->t)return last->p;
 auto a=first;while(t>(a+1)->t)++a;
 auto b=a+1,prev=a==first?a:a-1,next=b==last?b:b+1;
 F span=b->t-a->t,u=(t-a->t)/span;
 auto m=(b->p-prev->p)*(span/(b->t-prev->t));
 auto n=(next->p-a->p)*(span/(next->t-a->t));
 return mix(a->p,b->p,u*u*(3-2*u))+m*(u*(1-u)*(1-u))-n*(u*u*(1-u));
}
// A single skin surface through the elbow. The bend plane follows the arm.
void paceArm(V s,V e,V w,V inward,V up,V back){
 V u=(e-s).unit(),v=(w-e).unit(),mid=(u+v).unit();
 V lateral=u.cross(v);
 if(lateral.len()<.025)lateral=ortho(back,mid);
 lateral=lateral.unit();
 struct Section { V p,d;F radius; };
 vector<Section> sections={
   {s+u*13,u,6.25},{s+u*19,u,6.12},{e-u*6,u,5.25},
   {e-u*3,(u+mid).unit(),4.94},{e,mid,4.92},
   {e+v*3,(mid+v).unit(),5.07},{e+v*7,v,5.24},
   {e+v*13,v,4.85},{w-v*8,v,3.72},{w,v,3.28},{w+v*1.4,v,3.1}};
 const int n=20;
 vector<array<Vertex,n>> bands(sections.size());
 for(int i=0;i<(int)sections.size();i++){
   auto [point,dir,radius]=sections[i];
   V right=ortho(lateral,dir),front=dir.cross(right);
   for(int k=0;k<n;k++){
     F f=k*2*pi/n;
     V normal=right*cos(f)+front*sin(f);
     bands[i][k]={point+normal*radius,normal};
   }
   if(!i)continue;
   for(int k=0;k<n;k++){
     int next=(k+1)%n;
     auto a=bands[i-1][k],b=bands[i-1][next],c=bands[i][k],d=bands[i][next];
     scene.push_back({a,b,c,skin});scene.push_back({b,d,c,skin});
   }
 }
 // The yoke overlaps the shoulder blade and rounds over the deltoid.
 patch={5,s,e,back};
 V socket=s+inward*6+up*.6;
 egg(socket,10.8,7.95,9.5,cloth,up,inward);
 egg(s+u*1.8,8.85,9.15,8.95,cloth,u,back);
 V hem=s+u*18.8;
 loft(s,hem,cloth,{{0,8.85},{.23,9.03},{.45,8.74},{.64,8.13},{.73,8.35},{.88,7.67},{.98,7.9},{1,7.74},{1,5.82}},back,.34,28);
 rod(hem-u*1.92,hem-u*.45,8.08,teal,8.1,28);
 rod(w-v*6.2,w-v*.3,4.18,white,3.82);
 patch={};
}
void pacer(F t){
 jersey=18;
 // Four alternating strides before the bound, two decelerating steps after.
 F cycle=(t+692)/444;
 F wave=cos(2*pi*(cycle+.34)),running=1-smooth(-741,-537,t);
 F tail=smooth(530,1210,t);
 V hip=curve(t,{{-739,{0,92,0}},{-660,{-2,89,0}},{-530,{1,102,0}},
 {-425,{3,111,0}},{-335,{4,102,0}},{-247,{3,91,0}},{-188,{1,85,0}},
 {-97,{0,85,0}},{-25,{-3,92,0}},{70,{-4,92,0}},{190,{0,87,0}},
 {310,{2,91,0}},{460,{0,94,0}},{590,{-2,88,0}},{780,{1,95,0}},
 {946,{2,89,0}},{1140,{0,93,0}},{1370,{0,92,0}}});
 hip.y+=running*(2-4*cos(4*pi*cycle));hip.x-=running*wave*2;
 // Wind up with the left side pointing down the wicket, then counter-rotate.
 V axis=curve(t,{{-735,{0,52,-16}},{-516,{5,54,-2}},{-378,{4,54,6}},
 {-241,{1,53,10}},{-139,{-6,54,7}},{-68,{-14,52,1}},
 {0,{-24,46,-14}},{94,{-24,27,-42}},{182,{-12,24,-48}},
 {330,{5,41,-33}},{560,{5,50,-18}},{870,{-3,52,-12}},{1280,{0,54,-4}}}).unit();
 V spine=hip+axis*54;
 F angle=curve(t,{{-731,{0}},{-540,{.5}},{-380,{1.1}},{-240,{1.26}},
 {-135,{1.02}},{-64,{.56}},{0,{-.08}},{112,{-1.03}},{232,{-1.27}},
 {425,{-.35}},{580,{.25}},{806,{-.31}},{1030,{.13}},{1360,{-.12}}}).x-.32*wave*running;
 V across=ortho({cos(angle),0,sin(angle)},axis),face=axis.cross(across);
 V pelvis={cos(angle*.48),0,sin(angle*.48)};
 for(int j:{-1,1}){
  V root=hip+pelvis*(j*8.25);
  F phase=cycle+(j>0?.5:0);phase-=floor(phase);
  V stride=curve(phase,{{0,{0,8,0}},{.115,{0,13,31}},{.29,{0,54,56}},
  {.49,{0,65,19}},{.69,{0,41,-27}},{.88,{0,12,-30}},{1,{0,8,0}}})+X*(j*9);
  V foot=j<0?curve(t,{
  {-692,{-9,8,0}},{-630,{-8,11,32}},{-537,{-7,48,55}},{-413,{-8,55,0}},
  {-270,{-10,47,-33}},{-159,{-13,30,-52}},{-96,{-13,8,-40}},{-27,{-12,8,-11}},
  {62,{-11,8,23}},{150,{-13,21,52}},{257,{-23,53,59}},{385,{-19,46,10}},
  {520,{-12,16,-33}},{585,{-11,8,-23}},{690,{-10,9,17}},{811,{-12,35,39}},
  {960,{-14,31,0}},{1160,{-16,8,-17}},{1370,{-16,8,0}}}):
  curve(t,{{-700,{11,63,18}},{-590,{9,46,-18}},{-483,{11,40,-18}},{-352,{14,28,-33}},
  {-248,{12,8,-19}},{-195,{10,8,9}},{-95,{12,21,55}},{0,{24,54,73}},
  {88,{32,77,66}},{169,{27,60,23}},{241,{22,30,-30}},{292,{13,8,-32}},
  {391,{11,8,16}},{488,{10,34,47}},{595,{11,48,19}},{738,{11,22,-24}},
  {834,{12,8,-20}},{950,{14,8,13}},{1090,{15,24,28}},{1230,{16,14,1}},{1370,{16,8,-12}}});
  foot=mix(foot,stride,running);foot.y=max(8.,foot.y);
  F trail=smooth(18,55,foot.z)*smooth(23,55,foot.y);
  V knee=joint(root,foot,{.095*j,-1.55*trail,-1},45,44);
  V dir=V{.13*j+(j==1?.51*smooth(-465,-246,t)*(1-smooth(-220,-60,t)):0),0,-1}.unit();
  F pitch=sat((foot.y-9)/43)*smooth(-22,32,foot.z);
  leg(root,knee,foot,dir,false,false,pitch*1.28);
 }
 jersey=18;shirtUp=axis;shirtRight=across;shirtBack=across.cross(axis);shirtOrigin=spine-axis*7;
 patch={6,hip,hip+Y,pelvis};
 loft(hip-Y*14,hip+Y*7,cloth,{{0,.1},{.12,10,.8},{.34,15.9,.716},{.55,17,.74},{.84,16,.74},{1,14,.78}},pelvis,.4,32);
 patch={1,hip,spine,across};torso(hip,spine,across,face,0);patch={};
 V neck=spine+mix(axis,Y,.36)*15.6+V{0,0,-6};
 rod(spine,neck,6,skin);
 rod(spine+axis*3,spine+axis*7,9.8,white,8.7);
 rod(spine+axis*5.8,spine+axis*7.1,9.3,teal,8.9);patch={2,neck,neck+Y,X};head(neck,{.12+tail*.24,-.08-.18*smooth(45,250,t),-1},0);
 for(int j:{-1,1}){
  // Lead with the shoulder girdle as the arm rises, then let it roll forward.
  auto target=[&](F t){
  V reach=j<0?curve(t,{
  {-730,{-8,-30,-10}},{-550,{-13,-24,-25}},{-416,{-4,7,-34}},
  {-310,{3,39,-36}},{-238,{4,57,-21}},{-176,{4,58,-16}},
  {-99,{-5,14,-57}},{-37,{-16,-37,-31}},{21,{-3,-44,2}},
  {127,{3,-32,15}},{293,{-19,-48,17}},{460,{-19,-46,-28}},
  {649,{-10,-43,-13}},{871,{-7,-51,16}},{1100,{-6,-52,-14}},{1320,{-9,-57,5}}}):
  curve(t,{{-724,{14,-12,-40}},{-600,{17,-14,-39}},{-477,{8,4,-32}},
  {-362,{-9,11,-35}},{-274,{-9,-16,-42}},{-208,{4,-48,-24}},
  {-150,{16,-49,31}},{-105,{22,-14,56}},{-65,{29,27,48}},
  {-32,{26,53,24}},{0,{10,61,-8}},{33,{-8,46,-42}},{64,{-27,4,-55}},
  {103,{-37,-39,-30}},{175,{-34,-48,9}},{268,{-1,-42,30}},
  {417,{21,-44,26}},{616,{13,-37,-26}},{813,{13,-49,-16}},
  {1010,{11,-54,9}},{1200,{11,-51,-16}},{1360,{9,-56,-6}}});
    return reach;
  };
  // Smooth the gather and pull-down over a short symmetric window.
  V reach=(target(t-32)+target(t-16)*4+target(t)*6+target(t+16)*4+target(t+32))*(1./16);
  F swing=j*wave;
  V pump={j*(5.+2*swing),-26+18*swing,-20-28*swing};
  reach=mix(reach,pump,running);
  F straight=j>0?smooth(-270,-158,t)*(1-smooth(94,248,t)):smooth(-343,-244,t)*(1-smooth(-151,-36,t));
  // Rotate the straight arm on an arc. Preserve the release direction exactly.
  if(j>0 && t>-210 && t<182){
    V arc=curve(t,{{-210,{-2.08,.08}},{-181,{-1.53,.19}},{-151,{-.93,.28}},{-98,{-.12,.41}},
      {-50,{.78,.48}},{0,{pi/2+atan2(8.,61.),10./sqrt(3885.)}},
      {50,{2.78,-.29}},{99,{3.73,-.566}},{156,{4.49,-.58}},{182,{4.93,-.53}}});
    F l=sqrt(1-arc.y*arc.y);
    V dir={arc.y,l*sin(arc.x),l*cos(arc.x)};
    reach=mix(reach,dir*62,smooth(-210,-149,t)*(1-smooth(90,182,t)));
  }
  F lift=smooth(-.1,.92,reach.unit().y);
  V s=spine+across*(j*(17.35+1.65*lift))-axis*(3.6-1.6*lift);
  F bend=acos(clamp(reach.len()/62.,.1,1.))*(1-straight);
  V w=s+reach.unit()*(62*cos(bend));
  V pole=mix(V{.69*j,-.76,1},V{.29*j,-.91,1},running);
  V e=joint(s,w,pole,31,31);
  paceArm(s,e,w,across*(-j),axis,shirtBack);
  V d=(w-e).unit(),side=ortho(X,d),out=side.cross(d);
  F snap=j>0?smooth(-30,38,t)*(1-smooth(95,191,t)):0;
  V palm=(d-Z*(.73*snap)).unit();
  egg(w+palm*2.3,4.1,5.6,2.7,skin,palm,side);
  for(int n=0;n<4;n++){
   V start=w+palm*4+side*((n-1.5)*1.8);
   rod(start,start+palm*(5-abs(n-1.4)) +out*(j>0&&t<0?2:0),1.05,skin,.79);
  }
  rod(w+side*3,w+side*5+palm*4,1.52,skin,1);
  if(j>0){
   V center=w+palm*8;
   if(t<0){egg(center,6.3,6.3,6.3,red);
   V seam=(side*.56+palm).unit();
   rod(center-seam*.38,center+seam*.38,6.36,white);
   for(int n=-1;n<=1;n++){
     V knuckle=w+palm*4+side*(n*2.25)+out*4.4;
     rod(w+side*(n*2.25),knuckle,1.13,skin);
     rod(knuckle,knuckle+palm*4+out*1.45,1.07,skin,.84);
   }}
   if(t==0)cout<<center.x<<" "<<center.dot(eye.cross(X))<<endl;
  }
 }
}
void field(int role,F t){
 int mode=int(t)/9;
 F p=(int(t)%9)/8.;
 bool slip=mode==0,keep=mode==1,ump=mode==2,runner=mode==3;
 V hip,spine,across,forward,look;
 if(slip||keep){
  hip={-9*p,keep?49.:67.,-18};spine={-26*p,keep?88.:103.,11};
  across=X;forward=Z;look=V{-.07-p*.37,-.12,1};
 }else{
  hip={0,92,0};spine={0,146,0};forward=Z*-1;across=X;look=forward;
  if(runner){hip.x=-2;spine.x=-7-p*4;spine.z=-10;look.x=-.58;across=V{1,0,-.36}.unit();}

 }
 for(int j:{-1,1}){
  V ankle{18.*j,8,0},dir=V{.18*j,0,-1}.unit(),root=hip+across*(9*j);
  if(slip||keep){ankle.x=42*j;dir=V{.52*j,0,1}.unit();}
  if(runner){ankle.x=j*14;ankle.z=j*-8;}
  V knee=joint(root,ankle,(slip||keep)?V{.68*j,0,1}:V{.15*j,0,-1},45,44);
  leg(root,knee,ankle,dir,runner,ump);
 }
 if(runner){
  jersey=7;
  shirtUp=(spine-hip).unit();shirtRight=ortho(across,shirtUp);
  shirtBack=shirtRight.cross(shirtUp);shirtOrigin=spine-shirtUp*7;
 }
 torso(hip,spine,across,forward,ump?2:0);
 V neck=spine+Y*17+forward*(slip||keep?10:4);
 rod(spine,neck,6,skin);
 head(neck,look,ump?2:runner?1:3);
 for(int j:{-1,1}){
  V s=spine+across*(j*18)-Y*3,w,e;
   w=keep||slip?V{j*7.-p*26,spine.y-55+p*13,36}:ump?V{j*3.,93,19}:V{j*25.,85,4};
   e=joint(s,w,V{j*.85,-.25,slip||keep?-.35:.62},31,30);
  arm(s,e,w,ump);
  if(runner||keep)glove(w,Y*-1,X*-1);
  else egg(w,4.1,6,4.6,skin,(w-e).unit());
  if(runner&&j<0)bat(w,V{-.18,-.98,0});
 }
}
int main(int argc,char**argv){
 int model=atoi(argv[1]);F t=atof(argv[2]);int w=atoi(argv[3]);
 if(model==9 && !ifstream("pages/paint.rgba",ios::binary).read((char*)atlas,sizeof atlas))return 1;
 if(model<5)batter(model,t);else if(model==9)pacer(t);else field(model,t);
 render(argv[4],w,w,w/264.,atoi(argv[5]));
}
