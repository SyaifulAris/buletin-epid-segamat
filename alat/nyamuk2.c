// SDF renderer: scene 0 mosquito, 1 corynebacterium, 2 leptospira, 3 virus
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct{float x,y,z;}V;
static inline V v(float x,float y,float z){V r={x,y,z};return r;}
static inline V add(V a,V b){return v(a.x+b.x,a.y+b.y,a.z+b.z);}
static inline V sub(V a,V b){return v(a.x-b.x,a.y-b.y,a.z-b.z);}
static inline V mul(V a,float s){return v(a.x*s,a.y*s,a.z*s);}
static inline V mm(V a,V b){return v(a.x*b.x,a.y*b.y,a.z*b.z);}
static inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline float len(V a){return sqrtf(dot(a,a));}
static inline V nrm(V a){return mul(a,1/(len(a)+1e-9f));}
static inline V cross(V a,V b){return v(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
static inline float cl(float x,float a,float b){return x<a?a:x>b?b:x;}
static inline float ss(float a,float b,float x){x=cl((x-a)/(b-a),0,1);return x*x*(3-2*x);}
static inline float mixf(float a,float b,float t){return a+(b-a)*t;}
static inline V mix(V a,V b,float t){return add(mul(a,1-t),mul(b,t));}
static inline float smin(float a,float b,float k){float h=cl(.5f+.5f*(b-a)/k,0,1);return mixf(b,a,h)-k*h*(1-h);}
static inline float hs(int x,int y,int z){unsigned h=x*374761393u+y*668265263u+z*2147483647u*3u+z*1274126177u;h=(h^(h>>13))*1274126177u;return ((h^(h>>16))&0xffffff)/(float)0xffffff;}
static float noise(V p){int i=floorf(p.x),j=floorf(p.y),k=floorf(p.z);float a=p.x-i,b=p.y-j,c=p.z-k;a=a*a*(3-2*a);b=b*b*(3-2*b);c=c*c*(3-2*c);
 #define H(X,Y,Z) hs(i+X,j+Y,k+Z)
 return mixf(mixf(mixf(H(0,0,0),H(1,0,0),a),mixf(H(0,1,0),H(1,1,0),a),b),mixf(mixf(H(0,0,1),H(1,0,1),a),mixf(H(0,1,1),H(1,1,1),a),b),c);}
static float fbm(V p){return .5f*noise(p)+.27f*noise(mul(p,2.1f))+.15f*noise(mul(p,4.3f))+.08f*noise(mul(p,8.7f));}
static inline float cap(V p,V a,V b,float r1,float r2,float*t){V pa=sub(p,a),ba=sub(b,a);float h=cl(dot(pa,ba)/dot(ba,ba),0,1);if(t)*t=h;return len(sub(pa,mul(ba,h)))-mixf(r1,r2,h);}
static inline float ell(V p,V c,V r){V q=sub(p,c);V a=v(q.x/r.x,q.y/r.y,q.z/r.z),b=v(a.x/r.x,a.y/r.y,a.z/r.z);float k0=len(a),k1=len(b);return k0<1e-5f?-r.y:k0*(k0-1)/k1;}
int KL=0;int SC;V BGC={.34f,.012f,.008f},RIM={2.6f,.32f,.12f};
typedef struct{float d;int m;float t;}Hit;
static inline void U(Hit*h,float d,int m,float t){if(d<h->d){h->d=d;h->m=m;h->t=t;}}
#define MAXS 400
typedef struct{V a,b;float r1,r2;int m;float t0,t1;}Seg; Seg S[MAXS];int nS=0;
static void seg(V a,V b,float r1,float r2,int m,float t0,float t1){Seg s={a,b,r1,r2,m,t0,t1};S[nS++]=s;}
static float ground(V p){if(KL)return p.y-.035f*(fbm(mul(p,1.2f))-.5f)-.016f*noise(v(p.x*13,0,p.z*13))+.010f*powf(fabsf(sinf(p.x*9+4*noise(mul(p,2.3f)))),18)+.10f*expf(-9*((p.x+1.32f)*(p.x+1.32f)+p.z*p.z))-.09f*expf(-2.2f*((p.x+1.32f)*(p.x+1.32f)+p.z*p.z));return p.y-.05f*(fbm(mul(p,1.6f))-.5f)-.03f*fbm(v(p.x*7,0,p.z*7))+.12f*expf(-6*((p.x+1.32f)*(p.x+1.32f)+p.z*p.z));}
static float abR(float t){return mixf(.15f,.31f,ss(0,.38f,t))*mixf(1,.32f,ss(.62f,1.0f,t));}
static Hit mapM(V p){Hit h={1e9,0,0};float t;
 float g=ground(p);U(&h,g*.8f,1,0);
 V q=p;float bb=len(sub(p,v(.3f,.95f,0)))-2.9f;if(bb>.6f){U(&h,bb,2,0);return h;}
 // thorax + head
 float th=ell(p,v(0,1.13f,0),v(.44f,.37f,.33f));th=smin(th,ell(p,v(.16f,1.02f,0),v(.36f,.31f,.27f)),.1f);
 th+=.012f*sinf(38*p.x+5*p.z)*sinf(41*p.z)*sinf(33*p.y);U(&h,th*.85f,2,0);
 float hd=len(sub(p,v(-.57f,.93f,0)))-.17f;hd=smin(hd,cap(p,v(-.3f,1.05f,0),v(-.55f,.94f,0),.1f,.08f,0),.06f);U(&h,hd,2,1);
 V e=v(q.x,q.y,fabsf(q.z));float ey=len(sub(e,v(-.62f,.95f,.1f)))-.145f;ey+=.004f*sinf(95*p.x)*sinf(95*p.y)*sinf(95*p.z);U(&h,ey,3,0);
 // abdomen, curved
 {V a=v(.34f,1.0f,0),b=v(1.85f,.86f,0);V ba=sub(b,a);float tt=cl(dot(sub(p,a),ba)/dot(ba,ba),0,1);V c=add(a,mul(ba,tt));c.y-=.16f*sinf(3.14f*tt)*.7f;
  float r=abR(tt)*(1-.045f*powf(fabsf(cosf(tt*3.14159f*7)),12));float d=(len(sub(p,c))-r)*.75f;if(d<h.d){h.d=d;h.m=4;h.t=tt;}}
 for(int i=0;i<nS;i++){V m=mul(add(S[i].a,S[i].b),.5f);float bd=len(sub(p,m))-len(sub(S[i].b,S[i].a))*.5f-.06f;if(bd>h.d)continue;float d=cap(p,S[i].a,S[i].b,S[i].r1,S[i].r2,&t);if(d<h.d){h.d=d;h.m=S[i].m;h.t=mixf(S[i].t0,S[i].t1,t);}}
 return h;}
static Hit mapS(V p){Hit h={1e9,0,0};float t;
 if(SC==3){for(int i=0;i<nS;i++){V c=S[i].a;float R=S[i].r1;V q=mul(sub(p,c),1/R);float l=len(q);if(l>1.6f){U(&h,(l-1.45f)*R,2,0);continue;}
   float d=l-1+.03f*(fbm(add(mul(q,5),v(i*7,0,0)))-.5f);int m=5;float tt=0;
   // fibonacci spikes
   V n=mul(q,1/(l+1e-6f));float best=1e9;int N=90;float ph=acosf(cl(n.y,-1,1));int k0=(int)((1-cosf(ph))*.5f*N);
   for(int k=k0-22;k<=k0+22;k++){if(k<0||k>=N)continue;float y=1-2*(k+.5f)/N,r=sqrtf(1-y*y),a=k*2.399963f+i;V s=v(r*cosf(a),y,r*sinf(a));float st=cap(q,mul(s,.95f),mul(s,1.2f),.022f,.02f,0);float kn=len(sub(q,mul(s,1.25f)))-.06f;kn=smin(st,kn,.05f);if(kn<best)best=kn;}
   if(best<d){tt=ss(1.05f,1.22f,l);m=6;}d=smin(d,best,.05f);U(&h,d*R*.8f,m,tt);}
  return h;}
 float wob=0;V w=p;if(SC==1)wob=.02f*(fbm(mul(p,6))-.5f)+.008f*(noise(mul(p,28))-.5f);
 for(int i=0;i<nS;i++){Seg*s=&S[i];
  if(SC==1){float bd=len(sub(p,mul(add(s->a,s->b),.5f)))-len(sub(s->b,s->a))*.5f-s->r2-.1f;if(bd>h.d)continue;if(bd>.5f){U(&h,bd,5,0);continue;}float d=cap(p,s->a,s->b,s->r1,s->r2,&t);d+=.018f*powf(fabsf(cosf(t*3.14f*s->t0)),14)*(t>.04f&&t<.96f);U(&h,d+wob,5,t);}
  else{ // helix along a->b
   V ax=sub(s->b,s->a);float L=len(ax);ax=mul(ax,1/L);V u=nrm(cross(ax,v(.3f,1,.2f))),w2=cross(ax,u);V q=sub(p,s->a);float z=dot(q,ax);float bd=cap(p,s->a,s->b,.45f,.45f,0);if(bd>.4f){U(&h,bd,5,0);continue;}
   float zc=cl(z,0,L);float hook=.32f*powf(cl(fabsf(zc/L-.5f)*2-.72f,0,1)/.28f,2);float cx=dot(q,u)-hook-.12f*sinf(zc*1.1f+i),cy=dot(q,w2)-.1f*cosf(zc*.9f+i*2);float A=s->r2,k=s->t0;
   float d=sqrtf((cx-A*cosf(k*zc))*(cx-A*cosf(k*zc))+(cy-A*sinf(k*zc))*(cy-A*sinf(k*zc))+(z-zc)*(z-zc))-s->r1;U(&h,d*.55f,5,zc/L);}}
 (void)w;return h;}
static inline Hit map(V p){return SC==0?mapM(p):mapS(p);}
static V N(V p,float e){float a=map(add(p,v(e,-e,-e))).d,b=map(add(p,v(-e,-e,e))).d,c=map(add(p,v(-e,e,-e))).d,d=map(add(p,v(e,e,e))).d;return nrm(v(a-b-c+d,-a-b+c+d,-a+b-c+d));}
static float shadow(V p,V l,float mx){float r=1,t=.03f;for(int i=0;i<40&&t<mx;i++){float d=map(add(p,mul(l,t))).d;r=fminf(r,9*d/t);if(d<.002f)return 0;t+=cl(d,.02f,.3f);}return cl(r,0,1);}
static float ao(V p,V n){float s=0,w=1;for(int i=1;i<=4;i++){float d=.06f*i;s+=w*(d-map(add(p,mul(n,d))).d);w*=.7f;}return cl(1-2.2f*s,0,1);}
static V bg(V rd,float px,float py){ // px,py in -1..1
 V c;float g;
 if(SC==0){float dx=px-.12f,dy=(py-.30f)*1.25f;g=expf(-1.7f*(dx*dx+dy*dy));c=mix(v(.012f,.004f,.006f),BGC,g);c=add(c,mul(add(mul(BGC,1.1f),v(.05f,.05f,.02f)),powf(g,6)*.5f));c=mul(c,.72f+.6f*fbm(v(px*2.2f,py*3,1.7f)));}
 else {float dx=px-.45f,dy=(py-.1f)*.8f;g=expf(-1.5f*(dx*dx+dy*dy));V a=mul(BGC,.6f);c=mix(v(.012f,.004f,.006f),a,g);c=mul(c,.6f+.8f*fbm(v(px*3,py*2.5f,SC)));}
 return c;}
static V wing(V ro,V rd,float tmax,V col){ // two translucent wings
 for(int k=0;k<2;k++){float sg=k?1:-1;V o=v(.12f,1.34f,sg*.16f);V ax=nrm(v(1,.30f,sg*.30f)),n=nrm(add(v(-.28f,1,0),v(0,0,sg*-.55f)));V bx=nrm(cross(n,ax));n=cross(ax,bx);
  float dn=dot(rd,n);if(fabsf(dn)<1e-4f)continue;float t=dot(sub(o,ro),n)/dn;if(t<0||t>tmax)continue;V q=sub(add(ro,mul(rd,t)),o);float x=dot(q,ax)/2.15f,y=dot(q,bx)*(k?1:-1);if(x<0||x>1)continue;
  float W=.31f*powf(sinf(3.14f*powf(x,.62f)),.7f);float yy=y/W;if(fabsf(yy)>1)continue;
  float ve=0;for(int i=0;i<6;i++){float c=-.8f+i*.32f;float bend=c*(.35f+.65f*ss(0,.5f,x));float dd=fabsf(yy-bend)*W;ve=fmaxf(ve,1-ss(.004f,.012f,dd));}
  float cr=fabsf(x-.45f-.05f*yy);ve=fmaxf(ve,(1-ss(.002f,.006f,cr))*.7f);float ed=ss(.90f,.99f,fabsf(yy));
  float fr=powf(1-fabsf(dn),2);float a=.13f+.25f*fr;V c=mix(v(.55f,.16f,.08f),v(1.0f,.55f,.32f),fr);c=mul(c,.7f+.5f*noise(v(x*9,yy*3,k)));
  col=mix(col,c,a);col=mix(col,v(.95f,.42f,.2f),.55f*fmaxf(ve,ed));}
 return col;}
static V shade(V ro,V rd,float px,float py){float t=0;Hit h;int hit=0;float glow=0;for(int i=0;i<170&&t<16;i++){h=map(add(ro,mul(rd,t)));if(h.d<.0012f*t*.35f){hit=1;break;}t+=h.d;}
 V B=bg(rd,px,py);V col=B;
 if(hit){V p=add(ro,mul(rd,t));V n=N(p,.0015f*t*.6f);V L=nrm(SC==0?v(-.55f,.9f,.75f):v(-.5f,.8f,.6f)),R=nrm(SC==0?v(.55f,.35f,-1):v(.8f,.25f,-.7f));
  V a;float sp=.4f,gl=40;V em=v(0,0,0);float vn=cl(-dot(rd,n),0,1);
  if(h.m==1){float f=fbm(mul(p,3));a=mix(add(mul(BGC,.07f),v(.012f,.008f,.008f)),add(mul(BGC,.20f),v(.02f,.02f,.02f)),f);sp=.35f;gl=25;float pr=expf(-14*((p.x+1.32f)*(p.x+1.32f)+p.z*p.z));if(KL){a=mix(v(.50f,.25f,.15f),v(.66f,.37f,.24f),f);a=mul(a,.86f+.28f*noise(v(p.x*26,1,p.z*26)));float rd2=(p.x+1.32f)*(p.x+1.32f)+p.z*p.z;a=mix(a,v(.72f,.10f,.07f),.75f*expf(-2.2f*rd2));pr=expf(-60*rd2);sp=.22f;gl=16;em=v(.03f,.008f,.004f);}a=mix(a,v(.55f,.0f,.0f),pr);sp+=pr;}
  else if(h.m==2){a=v(.035f,.022f,.022f);if(h.t==0){ // lyre marks
     float z=fabsf(p.z);float ly=1-ss(.012f,.026f,fabsf(z-(.13f+.08f*sinf((p.x+.1f)*5))));ly*=ss(1.12f,1.2f,p.y);float md=(1-ss(.006f,.014f,z))*ss(1.3f,1.36f,p.y);a=mix(a,v(.75f,.68f,.62f),fmaxf(ly,md*.6f));float sc=noise(v(p.x*16,p.y*16,p.z*16));if(p.y<1.12f&&sc>.72f)a=mix(a,v(.75f,.68f,.62f),.8f);}
     sp=.7f;gl=30;}
  else if(h.m==3){a=v(.10f,.006f,.004f);sp=1.5f;gl=90;em=v(.10f,.004f,.002f);}
  else if(h.m==4){float b=powf(fabsf(cosf(h.t*3.14159f*7)),8);float top=ss(-.1f,.75f,n.y);a=mix(v(.62f,.015f,.012f),v(.05f,.012f,.012f),fmaxf(top*.75f,ss(.75f,1,h.t)));a=mix(a,v(.70f,.55f,.48f),b*top*.8f);a=mix(a,v(.12f,.0f,.0f),b*(1-top)*.8f);sp=1.1f;gl=70;em=mul(v(.55f,.012f,.006f),(1-top)*(.35f+.65f*powf(vn,1.2f))*(1-ss(.7f,1,h.t)));}
  else if(h.m==7){float b=fmodf(h.t*1.0f,1);float w=ss(.76f,.79f,b)-ss(.97f,.995f,b);a=mix(v(.03f,.02f,.02f),v(.85f,.78f,.72f),w);sp=.5f;}
  else if(h.m==8){a=v(.06f,.03f,.025f);sp=.6f;}
  else if(h.m==5){float f=fbm(mul(p,SC==3?6:4));if(SC==1)a=mix(v(.50f,.16f,.03f),v(.85f,.42f,.10f),f);else if(SC==2)a=mix(v(.55f,.25f,.02f),v(.95f,.60f,.12f),f);else a=mix(v(.20f,.02f,.03f),v(.42f,.07f,.07f),f);sp=.45f;gl=22;}
  else {a=mix(v(.4f,.04f,.03f),v(.95f,.22f,.06f),h.t);sp=.6f;}
  float sh=shadow(add(p,mul(n,.01f)),L,5),A=ao(p,n);float d=cl(dot(n,L),0,1)*sh;float rm=cl(dot(n,R),0,1);V H=nrm(sub(L,rd)),H2=nrm(sub(R,rd));float fr=powf(1-vn,3);
  V kc=v(1.35f,1.15f,1.02f),rc=RIM;
  V c=mm(a,add(mul(kc,d),add(mul(rc,rm*.9f),mul(v(.16f,.09f,.10f),A))));
  c=add(c,mul(kc,sp*powf(cl(dot(n,H),0,1),gl)*sh*.55f));c=add(c,mul(rc,sp*powf(cl(dot(n,H2),0,1),gl*.4f)*.5f));
  c=add(c,mul(mul(RIM,.45f),fr*(h.m==1?.10f:.6f)*(.3f+.7f*A)));c=add(c,em);c=mul(c,.35f+.65f*A);
  float fog=1-expf(-powf(fmaxf(t-(SC==0?5.0f:5.2f),0)*(SC==0?.24f:.33f),1.5f));col=mix(c,B,cl(fog,0,1));}
 if(SC==0)col=wing(ro,rd,hit?t:99,col);
 return col;}
static float rnd(){return rand()/(float)RAND_MAX;}
int main(int c,char**g){SC=atoi(g[1]);if(getenv("KULIT"))KL=1;{char*e=getenv("TEMA");if(e)sscanf(e,"%f,%f,%f,%f,%f,%f",&BGC.x,&BGC.y,&BGC.z,&RIM.x,&RIM.y,&RIM.z);}int W=atoi(g[2]),Hh=atoi(g[3]),AA=atoi(g[4]);V ro,ta;float fov;srand(SC==1?11:SC==2?5:3);
 if(SC==0){ro=v(-2.7f,1.25f,5.2f);ta=v(.42f,.80f,0);fov=2.75f;
  // proboscis, palps
  seg(v(-.70f,.88f,0),v(-1.32f,-.05f,0),.036f,.017f,8,0,0);seg(v(-.70f,.90f,.06f),v(-.86f,.70f,.07f),.022f,.02f,7,.6f,1);seg(v(-.70f,.90f,-.06f),v(-.86f,.70f,-.07f),.022f,.02f,7,.6f,1);
  for(int s=-1;s<=1;s+=2){V a=v(-.68f,1.03f,s*.06f);for(int k=0;k<7;k++){V b=add(a,v(-.115f,.045f-.022f*k,s*.05f));seg(a,b,.012f,.009f,8,0,0);for(int j=0;j<5;j++){float q=j*1.2566f;seg(b,add(b,v(-.025f,.05f*sinf(q),.05f*cosf(q))),.0035f,.002f,8,0,0);}a=b;}}
  for(int s=-1;s<=1;s+=2){ // legs: fore, mid, hind
   V h0=v(-.16f,.88f,s*.16f),a1=v(-.75f,1.50f,s*.62f),a2=v(-1.05f,.42f,s*.95f),a3=v(-1.62f,.03f,s*1.20f);if(s>0){a1=v(-.62f,1.32f,.75f);}
   seg(h0,a1,.05f,.034f,7,0,1);seg(a1,a2,.032f,.024f,7,1,2);seg(a2,a3,.02f,.013f,7,2,6);
   h0=v(.02f,.82f,s*.18f);a1=v(.30f,1.55f,s*.95f);a2=v(.42f,.45f,s*1.35f);a3=v(.55f,.03f,s*1.95f);
   seg(h0,a1,.05f,.034f,7,0,1);seg(a1,a2,.032f,.024f,7,1,2);seg(a2,a3,.02f,.013f,7,2,6);
   h0=v(.2f,.86f,s*.17f);a1=v(1.0f,1.72f,s*.72f);a2=v(1.75f,1.02f,s*.95f);a3=v(2.35f,1.60f,s*1.05f);V a4=v(2.75f,2.05f,s*1.0f);
   seg(h0,a1,.05f,.034f,7,0,1);seg(a1,a2,.032f,.026f,7,1,2);seg(a2,a3,.022f,.018f,7,2,5);seg(a3,a4,.018f,.012f,7,5,8);}
  // hairs
  for(int i=0;i<70;i++){float a=rnd()*6.28f,u=rnd()*2-1;V n=v(sqrtf(1-u*u)*cosf(a),fabsf(u)*.9f+.1f,sqrtf(1-u*u)*sinf(a));V b=add(v(0,1.13f,0),v(n.x*.43f,n.y*.36f,n.z*.32f));seg(b,add(b,v(n.x*.13f+.05f,n.y*.13f,n.z*.13f)),.005f,.002f,8,0,0);}
 }else if(SC==1){ro=v(0,0,6);ta=v(0,0,0);fov=1.7f;for(int i=0;i<46;i++){V c1=v((rnd()*2-1)*4.6f+1.0f,(rnd()*2-1)*2.6f,-3.2f+rnd()*4.4f);if(i==0)c1=v(1.5f,.35f,1.6f);float a=rnd()*3.14f,b=(rnd()-.5f)*1.2f;float L=.55f+.35f*rnd();V d=v(cosf(a)*cosf(b)*L,sinf(a)*cosf(b)*L,sinf(b)*L);V p1=sub(c1,d),p2=add(c1,d);seg(p1,p2,.17f,.27f,5,3+(i%3),0);if(i%2==0){float a2=a+.7f+rnd()*.8f;V e=v(cosf(a2)*L*1.7f,sinf(a2)*L*1.7f,.2f);seg(add(p2,mul(nrm(e),.3f)),add(p2,e),.25f,.17f,5,4,0);}}}
 else if(SC==2){ro=v(0,0,6);ta=v(0,0,0);fov=1.7f;for(int i=0;i<13;i++){V c1=v((rnd()*2-1)*3.4f+.9f,(rnd()*2-1)*2.2f,-3.0f+rnd()*3.8f);if(i==0)c1=v(1.3f,.2f,1.7f);float a=(rnd()-.5f)*2.6f,b=(rnd()-.5f)*.9f,L=1.5f+.7f*rnd();if(i==0){a=.5f;b=.2f;L=1.9f;}V d=v(cosf(a)*cosf(b)*L,sinf(a)*cosf(b)*L,sinf(b)*L);seg(sub(c1,d),add(c1,d),.062f,.10f,5,15,0);}}
 else {ro=v(0,0,6);ta=v(0,0,0);fov=1.7f;seg(v(1.55f,.15f,1.2f),v(0,0,0),1.05f,0,5,0,0);seg(v(-1.2f,1.1f,-1.6f),v(0,0,0),.62f,0,5,0,0);seg(v(3.4f,1.5f,-1.8f),v(0,0,0),.75f,0,5,0,0);seg(v(-2.8f,-.7f,-2.2f),v(0,0,0),.7f,0,5,0,0);seg(v(3.7f,-1.5f,-1.2f),v(0,0,0),.6f,0,5,0,0);seg(v(.1f,-1.5f,-1.8f),v(0,0,0),.5f,0,5,0,0);seg(v(-4.2f,1.3f,-3),v(0,0,0),.6f,0,5,0,0);seg(v(1.2f,2.3f,-3.5f),v(0,0,0),.6f,0,5,0,0);}
 {char*e=getenv("CAM");if(e){sscanf(e,"%f,%f,%f,%f,%f,%f,%f",&ro.x,&ro.y,&ro.z,&ta.x,&ta.y,&ta.z,&fov);}}
 V f=nrm(sub(ta,ro)),r=nrm(cross(f,v(0,1,0))),u=cross(r,f);float asp=SC==0?(float)W:(float)W*.62f;unsigned char*o=malloc(W*Hh*3);float yo=SC==0?atof(c>5?g[5]:"0"):0;
 #pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<Hh;y++)for(int x=0;x<W;x++){V s=v(0,0,0);for(int j=0;j<AA;j++)for(int i=0;i<AA;i++){float X=(x+(i+.5f)/AA),Y=(y+(j+.5f)/AA);float a=(2*X-W)/asp,b=-(2*Y-Hh)/asp+yo;V rd=nrm(add(mul(f,fov),add(mul(r,a),mul(u,b))));float px=2*X/W-1,py=1-2*Y/Hh;V q=shade(ro,rd,px,py);float vg=1-.35f*(px*px*.6f+py*py*.5f);q=mul(q,vg*1.25f);
   q=v(q.x*(2.51f*q.x+.03f)/(q.x*(2.43f*q.x+.59f)+.14f),q.y*(2.51f*q.y+.03f)/(q.y*(2.43f*q.y+.59f)+.14f),q.z*(2.51f*q.z+.03f)/(q.z*(2.43f*q.z+.59f)+.14f));s=add(s,v(cl(q.x,0,1),cl(q.y,0,1),cl(q.z,0,1)));}
  s=mul(s,1.f/(AA*AA));unsigned char*P=o+3*(y*W+x);float gn=(hs(x,y,9)-.5f)*.018f;P[0]=255*cl(powf(s.x,.4545f)+gn,0,1);P[1]=255*cl(powf(s.y,.4545f)+gn,0,1);P[2]=255*cl(powf(s.z,.4545f)+gn,0,1);}
 printf("P6\n%d %d\n255\n",W,Hh);fwrite(o,1,W*Hh*3,stdout);}
