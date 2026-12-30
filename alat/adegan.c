// Adegan 3D untuk templat Buletin Epid Segamat. Guna: adegan <adegan> <kamera> <lebar> <tinggi> <aa> > fail.ppm
// 0 banjir, 1 salur darah, 2 makmal, 3 jentik-jentik, 4 taman perumahan, 5 paru-paru X-ray, 6 petugas PPE, 7 tikus
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
typedef float F; typedef struct{F x,y,z;}V;
#define I static inline
I V v(F x,F y,F z){V r={x,y,z};return r;} I V add(V a,V b){return v(a.x+b.x,a.y+b.y,a.z+b.z);} I V sub(V a,V b){return v(a.x-b.x,a.y-b.y,a.z-b.z);} I V mul(V a,F s){return v(a.x*s,a.y*s,a.z*s);} I V mm(V a,V b){return v(a.x*b.x,a.y*b.y,a.z*b.z);}
I F dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;} I F len(V a){return sqrtf(dot(a,a));} I V nrm(V a){return mul(a,1/(len(a)+1e-9f));} I V cross(V a,V b){return v(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
I F mx(F a,F b){return a>b?a:b;} I F mn(F a,F b){return a<b?a:b;} I F cl(F x,F a,F b){return x<a?a:x>b?b:x;} I F ss(F a,F b,F x){x=cl((x-a)/(b-a),0,1);return x*x*(3-2*x);} I F mixf(F a,F b,F t){return a+(b-a)*t;} I V mix(V a,V b,F t){return add(mul(a,1-t),mul(b,t));}
I F smin(F a,F b,F k){F h=cl(.5f+.5f*(b-a)/k,0,1);return mixf(b,a,h)-k*h*(1-h);}
I F hs(int x,int y,int z){unsigned h=x*374761393u+y*668265263u+z*2147483629u+z*1274126177u;h=(h^(h>>13))*1274126177u;return ((h^(h>>16))&0xffffff)/(F)0xffffff;}
static F noise(V p){int i=floorf(p.x),j=floorf(p.y),k=floorf(p.z);F a=p.x-i,b=p.y-j,c=p.z-k;a=a*a*(3-2*a);b=b*b*(3-2*b);c=c*c*(3-2*c);
#define H(X,Y,Z) hs(i+X,j+Y,k+Z)
 return mixf(mixf(mixf(H(0,0,0),H(1,0,0),a),mixf(H(0,1,0),H(1,1,0),a),b),mixf(mixf(H(0,0,1),H(1,0,1),a),mixf(H(0,1,1),H(1,1,1),a),b),c);}
static F fbm(V p){return .5f*noise(p)+.27f*noise(mul(p,2.1f))+.15f*noise(mul(p,4.3f))+.08f*noise(mul(p,8.7f));}
I F cap(V p,V a,V b,F r1,F r2){V pa=sub(p,a),ba=sub(b,a);F h=cl(dot(pa,ba)/(dot(ba,ba)+1e-9f),0,1);return len(sub(pa,mul(ba,h)))-mixf(r1,r2,h);}
I F ell(V p,V r){V a=v(p.x/r.x,p.y/r.y,p.z/r.z),b=v(a.x/r.x,a.y/r.y,a.z/r.z);F k0=len(a),k1=len(b);return k0<1e-5f?-r.y:k0*(k0-1)/k1;}
I F box(V p,V b,F r){V q=v(fabsf(p.x)-b.x+r,fabsf(p.y)-b.y+r,fabsf(p.z)-b.z+r);return len(v(mx(q.x,0),mx(q.y,0),mx(q.z,0)))+mn(mx(q.x,mx(q.y,q.z)),0)-r;}
I F cyl(V p,F r,F h){F a=sqrtf(p.x*p.x+p.z*p.z)-r,b=fabsf(p.y)-h;return mn(mx(a,b),0)+sqrtf(mx(a,0)*mx(a,0)+mx(b,0)*mx(b,0));}
I F tor(V p,F R,F r){F q=sqrtf(p.x*p.x+p.z*p.z)-R;return sqrtf(q*q+p.y*p.y)-r;}
I V ry(V p,F a){F c=cosf(a),s=sinf(a);return v(c*p.x+s*p.z,p.y,-s*p.x+c*p.z);} I V rx(V p,F a){F c=cosf(a),s=sinf(a);return v(p.x,c*p.y-s*p.z,s*p.y+c*p.z);} I V rz(V p,F a){F c=cosf(a),s=sinf(a);return v(c*p.x-s*p.y,s*p.x+c*p.y,p.z);}
int SC,CM; typedef struct{F d;int m;F t;}Hit; I void U(Hit*h,F d,int m,F t){if(d<h->d){h->d=d;h->m=m;h->t=t;}}
typedef struct{V a,b;F r,s;int m;F t;}Obj; Obj O[900];int nO=0; static Obj*put(V a,V b,F r,F s,int m,F t){Obj o={a,b,r,s,m,t};O[nO]=o;return &O[nO++];}
static F rnd(){return rand()/(F)RAND_MAX;}
// ---- bahagian ----
static void rumah(Hit*h,V p,F t){ // rumah kampung bertiang
 F bb=len(sub(p,v(0,1.2f,0)))-2.1f;if(bb>.5f){U(h,bb,1,0);return;}
 F b=box(sub(p,v(0,.95f,0)),v(.95f,.42f,.7f),.02f);b+=.006f*sinf(p.y*60)*(fabsf(p.y-.95f)<.4f);U(h,b,1,t);
 V q=sub(p,v(0,1.36f,0));F az=fabsf(q.z),roof=mx((az*.72f+q.y*.69f)-.62f,mx(-q.y-.06f,fabsf(q.x)-1.12f));F in=(az*.72f+q.y*.69f)-.56f;roof=mx(roof,-mx(in,-9));F g=mx(mx(in,-q.y),fabsf(q.x)-.93f);U(h,g*.9f,1,t);roof+=.012f*sinf(p.x*42);U(h,roof*.8f,2,0);
 V s=v(fabsf(p.x)-.8f,p.y,fabsf(p.z)-.58f);U(h,box(s,v(.05f,.56f,.05f),.01f),3,0);U(h,box(v(p.x,p.y,fabsf(p.z)-.58f),v(.05f,.56f,.05f),.01f),3,0);
 V w=v(fabsf(p.x)-.45f,p.y-1.0f,fabsf(p.z)-.70f);U(h,box(w,v(.19f,.2f,.022f),.005f),t>0?4:5,t);U(h,box(v(w.x,w.y,w.z-.012f),v(.012f,.2f,.02f),0),3,0);U(h,box(v(w.x,w.y,w.z-.012f),v(.19f,.012f,.02f),0),3,0);
 V w2=v(fabsf(p.x)-.95f,p.y-1.0f,p.z);U(h,box(w2,v(.022f,.2f,.2f),.005f),t>0?4:5,t);
 for(int i=0;i<4;i++)U(h,box(sub(p,v(0,.5f-i*.16f,.82f+i*.13f)),v(.24f,.02f,.07f),.005f),3,0);}
static void sawit(Hit*h,V p,F s,F t){p=mul(p,1/s);F bb=len(sub(p,v(.25f,2.1f,0)))-2.6f;if(bb>.6f){U(h,bb*s,6,0);return;}V a=v(0,-.5f,0);F d=9;for(int i=0;i<5;i++){F u=(i+1)/5.f;V b=v(.55f*u*u,-.5f+3.5f*u,.1f*u);d=smin(d,cap(p,a,b,.10f-.01f*i,.09f-.01f*i),.03f);a=b;}U(h,(d+.008f*sinf(p.y*38))*s*.8f,6,0);
 for(int i=0;i<11;i++){F an=i*.5712f*2+t,dr=.25f+.35f*((i*7)%5)/5.f;V q=ry(sub(p,a),an);F x=cl(q.x,0,1.5f),y=.55f*x-dr*x*x*.95f;V r=v(q.x-x,q.y-y,q.z);F w=.24f*sinf(3.14f*powf(x/1.5f,.6f))+.01f;F lf=box(v(r.x,r.y+fabsf(q.z)*.7f,r.z),v(.02f,.012f,w*(.72f+.28f*sinf(x*42))),0);U(h,lf*s*.55f,7,0);}}
static F spike(V q,F l){V n=mul(q,1/(l+1e-6f));int N=80;F best=9;F ph=(1-cl(n.y,-1,1))*.5f*N;int k0=ph;for(int k=k0-20;k<=k0+20;k++){if(k<0||k>=N)continue;F y=1-2*(k+.5f)/N,r=sqrtf(1-y*y),a=k*2.399963f;V s=v(r*cosf(a),y,r*sinf(a));F st=cap(q,mul(s,.95f),mul(s,1.2f),.024f,.02f),kn=len(sub(q,mul(s,1.25f)))-.065f;best=mn(best,smin(st,kn,.05f));}return best;}
static void orang(Hit*h,V p,F ph,F lamp){F bb=len(sub(p,v(0,1,0)))-1.45f;if(bb>.4f){U(h,bb,10,0);return;}F w=.012f*(fbm(v(p.x*4,p.y*8,p.z*4))-.5f);F lg=.16f*sinf(ph);
 F b=ell(sub(p,v(0,1.18f,0)),v(.27f,.40f,.20f));b=smin(b,ell(sub(p,v(0,.88f,0)),v(.25f,.26f,.20f)),.1f);
 for(int s=-1;s<=1;s+=2){V hip=v(s*.12f,.82f,0),kn=v(s*.14f,.45f,s*lg+.05f),ft=v(s*.15f,.09f,s*lg*1.6f);b=smin(b,cap(p,hip,kn,.13f,.11f),.07f);b=smin(b,cap(p,kn,ft,.11f,.10f),.05f);U(h,box(sub(p,v(s*.15f,.07f,s*lg*1.6f+.06f)),v(.09f,.075f,.16f),.05f),12,0);
  V sh=v(s*.27f,1.42f,0),el=v(s*.40f,1.12f,.05f-s*lg*.6f),ha=lamp>0&&s>0?v(.33f,1.08f,.42f):v(s*.42f,.84f,.12f-s*lg);b=smin(b,cap(p,sh,el,.11f,.09f),.08f);b=smin(b,cap(p,el,ha,.09f,.075f),.04f);U(h,len(sub(p,ha))-.082f,12,0);if(lamp>0&&s>0){V q=rx(sub(p,v(.33f,1.09f,.55f)),1.5708f);U(h,cyl(q,.05f,.12f),12,0);U(h,len(sub(p,v(.33f,1.09f,.67f)))-.05f,13,0);}}
 F hd=ell(sub(p,v(0,1.72f,-.01f)),v(.185f,.215f,.20f));b=smin(b,hd,.07f);b=smin(b,cap(p,v(0,1.5f,0),v(0,1.62f,0),.16f,.14f),.06f);U(h,b+w,10,0);
 U(h,ell(sub(p,v(0,1.765f,.075f)),v(.150f,.095f,.145f)),11,0);U(h,ell(sub(p,v(0,1.61f,.15f)),v(.075f,.07f,.085f)),12,0);for(int s=-1;s<=1;s+=2){V q=rz(sub(p,v(s*.095f,1.585f,.17f)),s*1.2f);U(h,cyl(q,.05f,.026f)-.008f,14,0);}
 U(h,box(sub(p,v(0,1.2f,-.24f)),v(.17f,.24f,.09f),.05f),12,0);}
static void tikus(Hit*h,V p,F t){F bb=len(sub(p,v(-.1f,.4f,0)))-1.75f;if(bb>.4f){U(h,bb,20,0);return;}F fu=.012f*(noise(mul(p,34))-.5f)+.013f*(noise(v(p.x*26,p.y*95+p.x*20,p.z*95))-.5f);
 F b=ell(sub(p,v(-.25f,.44f,0)),v(.56f,.40f,.34f));b=smin(b,ell(sub(p,v(.25f,.42f,0)),v(.38f,.29f,.26f)),.18f);b=smin(b,cap(p,v(.5f,.50f,0),v(.98f,.36f,0),.215f,.06f),.12f);
 for(int s=-1;s<=1;s+=2){b=smin(b,cap(p,v(.42f,.28f,s*.17f),v(.5f,.05f,s*.2f),.085f,.04f),.06f);b=smin(b,ell(sub(p,v(-.42f,.26f,s*.24f)),v(.25f,.24f,.13f)),.08f);U(h,cap(p,v(.5f,.035f,s*.2f),v(.64f,.02f,s*.22f),.04f,.022f),21,0);U(h,cap(p,v(-.40f,.04f,s*.3f),v(-.12f,.02f,s*.32f),.05f,.025f),21,0);
  V e=ry(rz(sub(p,v(.50f,.72f,s*.17f)),-.25f),s*.5f);F ea=mx(ell(e,v(.045f,.165f,.145f)),-ell(sub(e,v(.045f,0,0)),v(.04f,.13f,.112f)));U(h,ea*.8f,21,1);U(h,len(sub(p,v(.76f,.50f,s*.125f)))-.042f,22,0);
  for(int i=0;i<5;i++)U(h,cap(p,v(.96f,.36f,s*.05f),v(1.02f-.09f*i,.30f+.09f*i,s*(.42f+.03f*i)),.0035f,.0015f),23,0);}
 U(h,(b+fu)*.75f,20,0);U(h,len(sub(p,v(1.03f,.365f,0)))-.045f,21,0);V a=v(-.72f,.34f,0);F d=9;for(int i=1;i<=9;i++){F u=i/9.f;V c=v(-.72f-1.15f*u,.34f*(1-u)*(1-u)+.05f+.10f*sinf(u*5)*u,.42f*sinf(u*4.2f+t));d=smin(d,cap(p,a,c,.075f*(1-(u-.11f)*.8f),.075f*(1-u*.8f)),.02f);a=c;}U(h,(d+.004f*sinf(p.x*90))*.8f,21,0);}
static void larva(Hit*h,V p,F t){ // tergantung: sifon di atas (y=0), kepala di bawah
 F bb=len(sub(p,v(0,-.9f,0)))-1.25f;if(bb>.35f){U(h,bb,30,0);return;}V a=v(-.05f,-.30f,0);U(h,cap(p,v(.10f,-.01f,0),a,.035f,.07f),31,0);U(h,cap(p,a,v(-.27f,-.22f,0),.055f,.035f),30,0);for(int i=0;i<7;i++)U(h,cap(p,v(-.27f,-.22f,0),v(-.50f,-.30f+.05f*i,.12f*sinf(i*2.f)),.006f,.002f),33,0);
 F d=9;for(int i=1;i<=8;i++){F u=i/8.f;V c=v(-.05f+.30f*sinf(u*2.2f+t)*u,-.30f-.95f*u,.10f*sinf(u*3+t*2));F r=.085f+.012f*i;d=smin(d,cap(p,a,c,r*.92f,r),.012f);V m=mul(add(a,c),.5f);for(int s=-1;s<=1;s+=2)U(h,cap(p,m,add(m,v(.03f*s,-.03f,s*.30f)),.006f,.002f),33,0),U(h,cap(p,m,add(m,v(s*.30f,-.05f,.05f)),.006f,.002f),33,0);a=c;}U(h,d*.9f,30,0);
 V th=add(a,v(.01f,-.16f,0));F q=ell(sub(p,th),v(.235f,.19f,.215f));U(h,q,30,1);V hd=add(th,v(.02f,-.29f,.02f));U(h,ell(sub(p,hd),v(.155f,.145f,.15f)),31,0);for(int s=-1;s<=1;s+=2){U(h,len(sub(p,add(hd,v(s*.11f,.0f,.085f))))-.04f,32,0);U(h,cap(p,add(hd,v(s*.09f,-.09f,.03f)),add(hd,v(s*.20f,-.24f,.05f)),.013f,.006f),33,0);for(int i=0;i<5;i++)U(h,cap(p,add(th,v(s*.2f,0,0)),add(th,v(s*.48f,-.14f+.08f*i,.1f*sinf(i*3.f))),.006f,.002f),33,0),U(h,cap(p,add(hd,v(s*.03f,-.13f,.06f)),add(hd,v(s*(.02f+.03f*i),-.27f,.08f)),.006f,.002f),33,0);}}
static F air(V p){return .035f*(fbm(v(p.x*1.6f,0,p.z*2.6f))-.5f)+.012f*sinf(p.x*5+p.z*9+fbm(v(p.x,0,p.z))*5);}
static F tanah(V p){return SC==6?.05f*(fbm(v(p.x*1.3f,0,p.z*1.3f))-.5f):0;}
static Hit map(V p){Hit h={1e9,0,0};
 if(SC==0){U(&h,(p.y-air(p))*.8f,40,0);for(int i=0;i<nO;i++){V q=sub(p,O[i].a);if(O[i].m==1)rumah(&h,ry(q,O[i].r),O[i].t);else if(O[i].m==6)sawit(&h,ry(q,O[i].r),O[i].s,O[i].t);else if(O[i].m==8){q=rx(rz(q,O[i].t),.12f);F d=tor(q,.34f,.13f);d+=.012f*sinf(atan2f(q.z,q.x)*40)*(fabsf(q.y)>.0f);U(&h,d*.8f,8,0);}else if(O[i].m==9){q=rz(ry(q,O[i].r),O[i].t);U(&h,box(q,v(.55f,.03f,.09f),.01f),3,0);}else if(O[i].m==10){q=rz(q,1.45f);U(&h,mx(cyl(q,.09f,.2f),-9)-.01f,9,0);U(&h,cyl(sub(q,v(0,.24f,0)),.035f,.06f),9,0);}}}
 else if(SC==1){F r=sqrtf(p.x*p.x+p.y*p.y),R=2.35f+.18f*(fbm(v(p.x*1.4f,p.y*1.4f,p.z*.8f))-.5f)+.10f*sinf(p.z*1.7f);U(&h,(R-r)*.7f,50,0);
  for(int i=0;i<nO;i++){V q=sub(p,O[i].a);F l=len(q),s=O[i].s;if(l>s*1.55f+.3f){U(&h,l-s*1.45f,O[i].m,0);continue;}q=mul(q,1/s);l/=s;if(O[i].m==51){q=ry(rx(q,O[i].r),O[i].t);F rr=sqrtf(q.x*q.x+q.z*q.z);F th=.13f+.20f*rr*rr-.12f*rr*rr*rr*rr*1.35f;F d=mx(fabsf(q.y)-th,rr-.86f);F d2=sqrtf((rr-.74f)*(rr-.74f)+q.y*q.y)-.225f;d=smin(rr<.74f?fabsf(q.y)-th*.98f:9,d2,.06f);U(&h,d*s*.75f,51,rr);}else{q=ry(rx(q,O[i].r),O[i].t);F d=l-1+.03f*(fbm(mul(q,5))-.5f),b=spike(q,l);int m=b<d?53:52;U(&h,smin(d,b,.05f)*s*.8f,m,ss(1.05f,1.2f,l));}}}
 else if(SC==2){U(&h,p.y,60,0);
  {V q=ry(sub(p,v(.35f,0,0)),-.55f);F bb=len(sub(q,v(0,1.1f,0)))-1.75f;if(bb>.4f)U(&h,bb,61,0);else{ // mikroskop
   U(&h,box(sub(q,v(0,.09f,.0f)),v(.48f,.09f,.62f),.06f),61,0);F arm=9;V a=v(0,.15f,-.45f);for(int i=1;i<=7;i++){F u=i/7.f;V c=v(0,.15f+1.55f*u,-.45f-.20f*sinf(u*3.14f)+.28f*u*u);arm=smin(arm,box(sub(q,mul(add(a,c),.5f)),v(.115f,.17f,.12f),.05f),.08f);a=c;}U(&h,arm,61,0);
   U(&h,box(sub(q,v(0,.72f,.06f)),v(.36f,.035f,.34f),.02f),62,0);U(&h,box(sub(q,v(0,.765f,.10f)),v(.26f,.012f,.085f),.004f),64,0);U(&h,len(v(q.x,(q.y-.78f)*2.5f,q.z-.10f))*.4f-.03f,65,0);U(&h,cyl(sub(q,v(0,.33f,.06f)),.13f,.12f)-.02f,62,0);U(&h,cyl(sub(q,v(0,.47f,.06f)),.09f,.03f),66,0);
   V t=rx(sub(q,v(0,1.62f,.02f)),.42f);U(&h,cyl(sub(t,v(0,.18f,0)),.115f,.36f)-.015f,61,0);U(&h,cyl(sub(t,v(0,.60f,0)),.085f,.09f)-.01f,62,0);U(&h,cyl(sub(t,v(0,.70f,0)),.105f,.03f)-.012f,62,0);U(&h,cyl(sub(q,v(0,1.33f,.10f)),.19f,.05f)-.02f,62,0);
   for(int i=0;i<3;i++){F an=i*2.09f+1.57f;V o=v(.10f*cosf(an),1.13f+(i?.07f:0),.10f+.10f*sinf(an)-.10f);U(&h,cyl(sub(q,o),.05f,i?.09f:.16f)-.01f,i==1?67:63,0);}
   for(int s=-1;s<=1;s+=2){V k=rz(sub(q,v(s*.19f,.62f,-.42f)),1.5708f);U(&h,cyl(k,.13f,.05f)-.015f,62,0);U(&h,cyl(sub(k,v(0,-s*.07f,0)),.075f,.04f)-.01f,63,0);}}}
  for(int i=0;i<nO;i++){V q=sub(p,O[i].a);if(O[i].m==70){F l=len(q)-.62f;if(l>.3f){U(&h,l,70,0);continue;}F d=mx(cyl(q,.5f,.07f),-cyl(sub(q,v(0,.05f,0)),.47f,.07f));U(&h,d,70,0);U(&h,cyl(sub(q,v(0,-.02f,0)),.465f,.03f),71,O[i].t);for(int k=0;k<16;k++){F a=k*2.4f+O[i].t*9,rr=.40f*sqrtf((k+.5f)/16);U(&h,ell(sub(q,v(rr*cosf(a),.015f,rr*sinf(a))),v(.03f+.035f*hs(k,i,1),.022f,.03f+.035f*hs(k,i,1))),72,O[i].t);}}
   else if(O[i].m==73){F y=q.y,r=y<.62f?mixf(.40f,.10f,cl((y-.05f)/.57f,0,1)):.10f;F d=mx(sqrtf(q.x*q.x+q.z*q.z)-r,mx(-y,y-.92f))*.75f-.012f;U(&h,d,y<.36f?74:75,O[i].t);U(&h,tor(sub(q,v(0,.92f,0)),.105f,.022f),75,0);}
   else if(O[i].m==76){q=ry(q,O[i].r);U(&h,box(sub(q,v(0,.10f,0)),v(.86f,.05f,.17f),.02f),77,0);U(&h,box(sub(q,v(0,.46f,0)),v(.86f,.03f,.17f),.02f),77,0);U(&h,box(v(fabsf(q.x)-.83f,q.y-.27f,q.z),v(.035f,.25f,.17f),.02f),77,0);F x=cl(roundf(q.x/.26f),-2,2);V c=v(q.x-x*.26f,q.y,q.z);U(&h,cap(c,v(0,.2f,0),v(0,.78f,0),.075f,.075f),c.y<.55f?74:75,x==1?2:x==-1?1:0);U(&h,cyl(sub(c,v(0,.84f,0)),.09f,.055f)-.01f,x==1?67:63,0);}}}
 else if(SC==3){for(int i=0;i<nO;i++){V q=ry(mul(sub(p,O[i].a),1/O[i].s),O[i].r);if(O[i].m==30){Hit g={1e9,0,0};larva(&g,q,O[i].t);U(&h,g.d*O[i].s,g.m,g.t);}else{F l=len(q)-1.0f;if(l>.3f){U(&h,l*O[i].s,34,0);continue;}F d=ell(sub(q,v(0,-.3f,0)),v(.30f,.34f,.27f));V a=v(-.12f,-.52f,0);F e=9;for(int k=1;k<=6;k++){F u=k/6.f;V c=v(-.12f+.42f*sinf(u*2.8f),-.52f-.42f*sinf(u*3.0f)*(1-.25f*u)-.02f,0);e=smin(e,cap(q,a,c,.13f-.015f*k,.12f-.015f*k),.02f);a=c;}U(&h,smin(d,e,.06f)*O[i].s*.85f,34,0);for(int s=-1;s<=1;s+=2){U(&h,cap(q,v(.05f,-.06f,s*.1f),v(.10f,.04f,s*.16f),.03f,.045f)*O[i].s,31,0);U(&h,(len(sub(q,v(-.20f,-.3f,s*.18f)))-.06f)*O[i].s,32,0);}}}}
 else if(SC==4){U(&h,p.y,80,0);F gx=roundf(p.x/1.5f),gz=roundf(p.z/1.9f);for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++){int i=gx+a,j=gz+b;V q=v(p.x-i*1.5f,p.y,p.z-j*1.9f);if(i%4==2||i%4==-2){continue;}F r=hs(i,j,3);int hot=(i*3+j*5+77)%11==0;if(r<.13f&&!hot){for(int k=0;k<3;k++){V t=v((hs(i,j,k+5)-.5f)*.9f,0,(hs(i,j,k+9)-.5f)*1.1f);U(&h,cap(q,t,add(t,v(0,.25f,0)),.03f,.03f),83,0);U(&h,(len(sub(q,add(t,v(0,.42f,0))))-.22f-.03f*noise(mul(p,9)))*.8f,84,0);}continue;}
   F f=(j&1)?1:-1;V c=v(q.x,q.y,q.z*f);U(&h,box(sub(c,v(0,.24f,0)),v(.5f,.24f,.46f),.015f),hot?86:81,0);V g=sub(c,v(0,.48f,0));F rf=mx(fabsf(g.z)*.5f+g.y*.866f-.27f,mx(-g.y-.02f,fabsf(g.x)-.56f));U(&h,rf*.9f,hot?87:82,hs(i,j,1));U(&h,box(sub(c,v(-.18f,.17f,.47f)),v(.085f,.16f,.015f),.004f),85,0);U(&h,box(sub(c,v(.2f,.27f,.47f)),v(.13f,.09f,.015f),.004f),85,0);U(&h,box(sub(c,v(.33f,.10f,.62f)),v(.13f,.055f,.2f),.04f),88,hs(i,j,2));
   if(hot){V pn=sub(p,v(i*1.5f,1.75f+.0f*f,j*1.9f));F s=len(sub(pn,v(0,.30f,0)))-.30f;F co=cap(pn,v(0,-.42f,0),v(0,.2f,0),.0f,.235f);s=smin(s,co,.05f);U(&h,s,s>9?0:89,0);U(&h,len(sub(pn,v(0,.32f,.0f)))-.0f>.45f?9:len(v(pn.x,(pn.y-.32f),fabsf(pn.z)-.28f))-.12f,81,0);F rr=sqrtf(q.x*q.x+q.z*q.z);for(int k=1;k<=2;k++)U(&h,mx(fabsf(rr-.62f*k-.15f)-.025f,fabsf(p.y-.012f)-.006f),89,0);}}
  h.d=mn(h.d,.55f);}
 else if(SC==6){U(&h,(p.y-tanah(p))*.8f,41,0);for(int i=0;i<nO;i++)orang(&h,ry(sub(p,O[i].a),O[i].r),O[i].t,O[i].s);}
 else if(SC==7){U(&h,mx(box(sub(p,v(0,-.6f,-1.2f)),v(9,.6f,2.2f),.05f)+.03f*(fbm(mul(p,3))-.5f),-9)*.8f,42,0);U(&h,(p.y+.75f-air(p)*.6f)*.8f,43,0);{V q=sub(p,v(2.2f,.95f,-2.6f));q=rx(q,1.5708f);F r=sqrtf(q.x*q.x+q.z*q.z);U(&h,mx(fabsf(r-.95f)-.10f,fabsf(q.y)-.9f)+.02f*(fbm(mul(p,4))-.5f),42,1);}
  for(int i=0;i<nO;i++){V q=sub(p,O[i].a);if(O[i].m==20){q=mul(ry(q,O[i].r),1/O[i].s);Hit g={1e9,0,0};tikus(&g,q,O[i].t);U(&h,g.d*O[i].s,g.m,g.t);}else{q=rz(ry(q,O[i].r),O[i].t);if(O[i].m==24)U(&h,cyl(q,.13f,.21f)-.012f+.01f*noise(mul(q,14)),24,O[i].s);else U(&h,(len(q)-O[i].s-.07f*fbm(mul(p,6)))*.7f,25,0);}}}
 return h;}
static V N(V p,F e){F a=map(add(p,v(e,-e,-e))).d,b=map(add(p,v(-e,-e,e))).d,c=map(add(p,v(-e,e,-e))).d,d=map(add(p,v(e,e,e))).d;return nrm(v(a-b-c+d,-a-b+c+d,-a+b-c+d));}
static F shadow(V p,V l,F m){F r=1,t=.03f;for(int i=0;i<48&&t<m;i++){F d=map(add(p,mul(l,t))).d;r=mn(r,10*d/t);if(d<.0015f)return 0;t+=cl(d,.02f,.4f);}return cl(r,0,1);}
static F ao(V p,V n){F s=0,w=1;for(int i=1;i<=4;i++){F d=.07f*i;s+=w*(d-map(add(p,mul(n,d))).d);w*=.7f;}return cl(1-1.9f*s,0,1);}
static V langit(V d){ // latar mengikut adegan
 if(SC==0){F g=ss(-.05f,.5f,d.y);V c=mix(v(.10f,.16f,.20f),v(.008f,.018f,.035f),g);V M=nrm(CM==1?v(.55f,.38f,-1):v(.30f,.36f,-1));F m=dot(d,M);F disc=ss(.9905f,.9915f,m);F tx=.75f+.5f*fbm(mul(sub(d,M),26));c=add(c,mul(v(1.0f,.42f,.20f),disc*tx*1.5f));c=add(c,mul(v(.55f,.20f,.10f),powf(cl(m,0,1),60)*.75f));F cl_=ss(.42f,.75f,fbm(v(d.x*3+9,d.y*9,d.z*2)));return mix(c,v(.05f,.06f,.075f),cl_*.75f*ss(0,.15f,d.y));}
 if(SC==1){F g=powf(cl(-d.z,0,1),30);return add(v(.05f,.002f,.003f),mul(v(1.1f,.22f,.10f),g));}
 if(SC==2||SC==4)return v(1,1,1);
 if(SC==3){F u=ss(-.5f,.62f,d.y);V c=mix(v(.003f,.010f,.008f),v(.10f,.17f,.045f),u*u);F sh=fbm(v(d.x*7+d.y*2.2f,1,d.z*2));return add(c,mul(v(.26f,.34f,.09f),u*ss(.45f,.8f,sh)*.5f));}
 if(SC==6){F r=len(v(d.x*1.1f,(d.y-.05f)*1.3f,0));V c=mix(v(.80f,.30f,.06f),v(.018f,.008f,.007f),ss(0,.62f,r));return mul(c,.7f+.6f*fbm(v(d.x*4,d.y*4,2)));}
 if(SC==7){F r=len(v(d.x-.25f,(d.y-.15f)*1.2f,0));return mul(mix(v(.10f,.16f,.03f),v(.004f,.008f,.005f),ss(0,.75f,r)),.7f+.6f*fbm(v(d.x*4,d.y*4,5)));}
 return v(0,0,0);}
static V warna(V ro,V rd,int b,F*tt){F t=.02f,mxt=SC==1?22:SC==4?40:26;Hit h={0};int hit=0;for(int i=0;i<230&&t<mxt;i++){h=map(add(ro,mul(rd,t)));if(h.d<.0006f*(1+t)){hit=1;break;}t+=h.d;}*tt=hit?t:99;if(!hit)return langit(rd);
 V p=add(ro,mul(rd,t)),n=N(p,.0012f*(1+t*.5f));V L,K,R,rc,am;F wh=SC==2||SC==4;
 if(SC==0){L=nrm(v(.35f,.55f,-.6f));K=v(.75f,.38f,.24f);R=nrm(v(-.6f,.5f,.6f));rc=v(.12f,.20f,.28f);am=v(.035f,.055f,.075f);}
 else if(SC==1){L=nrm(sub(v(.6f,.9f,ro.z),p));K=v(1.25f,.92f,.80f);R=v(0,0,-1);rc=v(1.5f,.26f,.10f);am=v(.05f,.02f,.02f);}
 else if(SC==3){L=nrm(v(.2f,1,.25f));K=v(1.5f,1.6f,.85f);R=nrm(v(-.4f,.5f,-1));rc=v(.9f,1.2f,.35f);am=v(.05f,.075f,.04f);}
 else if(SC==6){L=nrm(v(-.3f,.7f,.8f));K=v(.10f,.12f,.16f);R=nrm(v(.15f,.35f,-1));rc=v(2.6f,1.0f,.25f);am=v(.035f,.028f,.03f);}
 else if(SC==7){L=nrm(v(.45f,.9f,.55f));K=v(.55f,.60f,.40f);R=nrm(v(.2f,.55f,-1));rc=v(.62f,.95f,.18f);am=v(.02f,.028f,.018f);}
 else{L=nrm(v(-.5f,.85f,.45f));K=v(1.0f,.97f,.93f);R=nrm(v(.7f,.3f,-.5f));rc=v(.18f,.2f,.24f);am=v(.36f,.38f,.41f);}
 V a=v(.5f,.5f,.5f),em=v(0,0,0);F sp=.3f,gl=30,rf=0;F f=fbm(mul(p,4));
 switch(h.m){case 1:a=mul(v(.20f,.16f,.13f),.6f+.8f*noise(v(p.x*2,p.y*24,p.z*2)));sp=.1f;break;case 2:a=mul(v(.16f,.09f,.07f),.6f+.8f*f);sp=.4f;break;case 3:a=v(.10f,.07f,.05f);break;case 4:a=v(.2f,.1f,.05f);em=mul(v(2.6f,1.25f,.35f),h.t*(.75f+.5f*noise(mul(p,5))));break;case 5:a=v(.01f,.012f,.016f);sp=1;break;case 6:a=mul(v(.12f,.10f,.08f),.6f+.8f*f);break;case 7:a=v(.02f,.05f,.03f);sp=.35f;break;case 8:a=v(.02f,.02f,.022f);sp=.8f;break;case 9:a=v(.10f,.30f,.30f);sp=1.2f;break;
 case 10:a=mul(v(.56f,.54f,.46f),.75f+.4f*f);sp=.35f;gl=18;break;case 11:a=v(.015f,.012f,.012f);sp=2.2f;gl=110;rf=.35f;break;case 12:a=v(.03f,.035f,.045f);sp=.7f;break;case 13:em=v(6,5.2f,3.6f);break;case 14:a=v(.42f,.06f,.04f);sp=.6f;break;
 case 20:a=mul(v(.105f,.085f,.066f),.45f+1.2f*noise(v(p.x*18,p.y*46,p.z*46)));sp=.35f;gl=12;break;case 21:a=mul(v(.42f,.22f,.18f),.8f+.4f*f);sp=.4f;break;case 22:a=v(.02f,0,0);sp=2.4f;gl=70;em=v(1.9f,.10f,.03f);break;case 23:a=v(.35f,.33f,.3f);break;case 24:a=h.t>.5f?v(.45f,.06f,.05f):v(.30f,.31f,.33f);sp=1.3f;gl=40;break;case 25:a=v(.02f,.022f,.024f);sp=1.1f;gl=26;break;
 case 30:a=mix(v(.42f,.30f,.12f),v(.62f,.48f,.22f),f);{F fr=1-cl(-dot(rd,n),0,1);em=mul(v(.30f,.22f,.06f),.35f+fr);F gu=ss(.8f,1,cl(-dot(rd,n),0,1));a=mix(a,v(.10f,.06f,.03f),gu*.7f);}sp=.8f;break;case 31:a=v(.20f,.09f,.03f);sp=1;break;case 32:a=v(.01f,.008f,.006f);sp=1.8f;break;case 33:a=v(.10f,.07f,.03f);break;case 34:a=mix(v(.26f,.14f,.05f),v(.40f,.24f,.10f),f);em=v(.05f,.03f,.01f);sp=1;break;
 case 40:a=v(.012f,.02f,.024f);rf=.55f;sp=0;break;case 41:a=mul(v(.045f,.036f,.034f),.6f+f);rf=.35f*ss(.45f,.62f,fbm(v(p.x*.9f,3,p.z*.9f)));sp=.5f;break;case 42:a=mul(v(.085f,.088f,.075f),.35f+1.1f*f);if(p.y>-.02f&&h.t<.5f)rf=.12f;sp=.5f;break;case 43:a=v(.015f,.03f,.012f);rf=.5f;break;
 case 50:a=mix(v(.10f,.005f,.008f),v(.26f,.025f,.022f),f);sp=.55f;gl=16;break;case 51:a=mix(v(.52f,.018f,.016f),v(.78f,.05f,.035f),h.t);sp=.7f;gl=26;break;case 52:a=mix(v(.10f,.20f,.13f),v(.28f,.42f,.20f),f);sp=.6f;break;case 53:a=mix(v(.3f,.42f,.12f),v(.92f,.85f,.25f),h.t);sp=.7f;break;
 case 60:case 80:a=v(1,1,1);sp=0;break;case 61:a=v(.80f,.82f,.84f);sp=.7f;gl=40;break;case 62:a=v(.055f,.065f,.08f);sp=1;gl=50;break;case 63:a=v(.42f,.45f,.49f);sp=1.4f;gl=60;break;case 64:a=v(.70f,.86f,.90f);sp=1.2f;break;case 65:a=v(.75f,.04f,.04f);sp=1;break;case 66:a=v(.9f,.9f,.7f);em=v(.6f,.55f,.35f);break;case 67:a=v(.78f,.05f,.05f);sp=.8f;break;
 case 70:a=v(.74f,.86f,.90f);sp=1.2f;gl=60;break;case 71:a=h.t>.5f?v(.72f,.14f,.10f):v(.90f,.80f,.52f);sp=.8f;gl=50;break;case 72:a=h.t>.5f?v(.95f,.90f,.75f):v(.30f,.42f,.18f);sp=.9f;break;case 74:a=h.t>1.5f?v(.10f,.45f,.62f):h.t>.5f?v(.93f,.62f,.10f):v(.66f,.03f,.04f);sp=1.4f;gl=70;em=mul(a,.12f);break;case 75:a=v(.80f,.90f,.93f);sp=1.6f;gl=80;break;case 77:a=v(.16f,.20f,.26f);sp=.6f;break;
 case 81:a=v(.93f,.92f,.90f);break;case 82:a=mix(v(.46f,.50f,.55f),v(.68f,.70f,.73f),h.t);break;case 83:a=v(.45f,.36f,.3f);break;case 84:a=v(.50f,.66f,.52f);break;case 85:a=v(.30f,.36f,.42f);sp=.9f;break;case 86:a=v(.95f,.42f,.36f);break;case 87:a=v(.80f,.05f,.05f);break;case 88:a=h.t>.6f?v(.25f,.3f,.38f):v(.85f,.86f,.88f);sp=1;break;case 89:a=v(.86f,.04f,.05f);sp=.9f;gl=50;em=v(.10f,0,0);break;}
 F sh=SC==1?1:shadow(add(p,mul(n,.012f)),L,SC==4?9:7),A=ao(p,n),d=cl(dot(n,L),0,1)*sh,vn=cl(-dot(rd,n),0,1),fr=powf(1-vn,4);
 if(SC==4&&h.m==80){F gx=p.x/1.5f;int ix=roundf(gx);int jl=(ix%4==2||ix%4==-2)&&1;F zz=fabsf(p.z/1.9f-floorf(p.z/1.9f)-.5f);int j2=((int)floorf(p.z/1.9f))&1;F r2=zz*1.9f;if(jl||(r2<.30f&&!j2)){a=v(.80f,.82f,.84f);F c=jl?fabsf(p.x-ix*1.5f):r2;if(c<.022f&&sinf((jl?p.z:p.x)*9)>0)a=v(1,1,1);}else a=v(.93f,.955f,.93f);}
 V c;if(wh&&(h.m==60||h.m==80)){F k=(.50f+.50f*sh)*(.55f+.45f*A);c=mm(a,v(k,k*1.0f,mn(1,k*1.02f)));F r=len(v(p.x-(SC==2?.3f:0),0,p.z));c=mix(c,v(1,1,1),SC==2?ss(2.6f,5.5f,r):0);}
 else{c=mm(a,add(mul(K,d),add(mul(rc,cl(dot(n,R),0,1)*(SC==6||SC==7?.9f:.6f)),mul(am,.4f+.6f*A))));V Hh=nrm(sub(L,rd));c=add(c,mul(K,sp*powf(cl(dot(n,Hh),0,1),gl)*sh*.5f));V H2=nrm(sub(R,rd));c=add(c,mul(rc,sp*powf(cl(dot(n,H2),0,1),gl*.5f)*.45f));if(!wh)c=add(c,mul(rc,fr*.55f*(.3f+.7f*A)*(h.m==40||h.m==43?0:1)));c=add(c,em);c=mul(c,.4f+.6f*A);
  if(SC==6)for(int i=0;i<nO;i++)if(O[i].s>0){V lp=add(O[i].a,ry(v(.33f,1.09f,.67f),-O[i].r)),D=ry(v(.05f,-.12f,1),-O[i].r);V q=sub(p,lp);F l=len(q);F sp2=ss(.86f,.97f,dot(nrm(q),nrm(D)));c=add(c,mul(mm(a,v(3.2f,2.8f,2.0f)),sp2/(1+l*l*.25f)*cl(-dot(n,nrm(q)),0,1)*2));}}
 if(rf>0&&b<1){V r=sub(rd,mul(n,2*dot(rd,n)));F t2;V q=warna(add(p,mul(n,.02f)),r,b+1,&t2);F k=rf*(.25f+.75f*powf(1-vn,3))*(h.m==11?1.6f:1.7f);c=add(mul(c,1-cl(k,0,1)*.6f),mul(q,cl(k,0,1)));}
 F fg=0;V fc=langit(rd);if(SC==0){fg=1-expf(-mx(t-5,0)*.075f);fc=v(.055f,.085f,.105f);}else if(SC==1){fg=1-expf(-t*t*.0045f);fc=v(.20f,.012f,.010f);}else if(SC==3)fg=1-expf(-powf(mx(t-2.6f,0)*.30f,1.4f));else if(SC==6)fg=1-expf(-powf(t*.088f,1.9f));else if(SC==7)fg=1-expf(-mx(t-3.2f,0)*.12f);else if(SC==4){fg=ss(15,27,t);}
 return mix(c,fc,cl(fg,0,1));}
// ---- paru-paru X-ray: kamiran ketumpatan ----
static V xray(V ro,V rd){F t=2.6f,dt=.045f;F ti=0,bo=0,tr=0,in=0;for(int i=0;i<120;i++,t+=dt){V p=add(ro,mul(rd,t));V q=v(fabsf(p.x),p.y,p.z);F body=ell(sub(p,v(0,-.1f,0)),v(1.75f,2.2f,.85f));if(body<.12f)ti+=dt*.10f*ss(.12f,-.12f,body);
  F lg=ell(rz(sub(q,v(.78f,-.05f,0)),.13f),v(.60f,1.32f,.58f));lg=mx(lg,-(len(sub(p,v(.28f,-.72f,.2f)))-.62f));lg=mx(lg,-(len(sub(q,v(.72f,-2.15f,0)))-1.12f));if(lg<.02f){F e=ss(-.10f,.02f,lg);ti+=dt*(.10f+.75f*e);
    for(int k=0;k<nO;k++)if(O[k].m==91){F d=len(sub(p,O[k].a))/O[k].s;if(d<1.3f)in+=dt*3.2f*ss(1.3f,.0f,d)*(.35f+1.1f*fbm(mul(p,6)));}}
  F sp=box(v(p.x,p.y,p.z+.62f),v(.13f,3,.13f),.05f);if(sp<0)bo+=dt*(1.0f+.6f*sinf(p.y*19));
  for(int k=0;k<9;k++){F y=1.35f-.30f*k,w=.80f+.62f*sinf(cl((k+1)/8.f,0,1)*1.9f);V r=v(p.x/w,(p.y-y+.30f*(p.z+.55f)+.10f*fabsf(p.x)),p.z/.70f);F rr=sqrtf(r.x*r.x+r.z*r.z)-1.0f;F d=sqrtf(rr*rr*.4f+r.y*r.y*.62f)-.052f;if(d<0&&!(p.z>.35f&&fabsf(p.x)<.35f))bo+=dt*2.1f*ss(0,-.03f,d);}
  F cb=cap(q,v(.10f,1.50f,.35f),v(1.45f,1.72f,.0f),.075f,.06f);if(cb<0)bo+=dt*2.0f;
  for(int k=0;k<nO;k++)if(O[k].m==90){V m=mul(add(O[k].a,O[k].b),.5f);if(len(sub(p,m))>len(sub(O[k].a,O[k].b))*.5f+.12f)continue;F d=cap(p,O[k].a,O[k].b,O[k].r,O[k].s);if(d<.012f)tr+=dt*2.6f*ss(.012f,-.012f,d);}}
 F gr=.9f+.2f*noise(mul(rd,240));V c=v(.004f,.010f,.020f);c=add(c,mul(v(.20f,.50f,.72f),(1-expf(-ti*1.15f))*.62f*gr));c=add(c,mul(v(.62f,.86f,1.0f),(1-expf(-bo*1.5f))*.62f*gr));c=add(c,mul(v(.45f,.85f,1.0f),(1-expf(-tr*2.4f))*.55f));F iv=1-expf(-in*1.1f);c=mix(c,v(1.7f,.16f,.06f),iv*.85f);c=add(c,mul(v(.9f,.10f,.03f),iv*iv*.6f));return c;}
static void cabang(V a,V d,F l,F r,int n){V b=add(a,mul(d,l));if(fabsf(b.x)>1.32f||b.y<-1.25f||b.y>1.2f)return;put(a,b,r,r*.78f,90,0);if(n<=0)return;for(int s=-1;s<=1;s+=2){V q=nrm(add(d,v(s*(.45f+.25f*rnd()),(rnd()-.5f)*.8f,(rnd()-.5f)*.7f)));cabang(b,q,l*(.70f+.14f*rnd()),r*.70f,n-1);}}
int main(int c,char**g){SC=atoi(g[1]);CM=atoi(g[2]);int W=atoi(g[3]),Hh=atoi(g[4]),AA=atoi(g[5]);V ro,ta;F fov=1.7f;srand(7+SC);
 #define C3(a,b,d,e,f,g_,h,i,j) if(CM==0){a;b;d;}else if(CM==1){e;f;g_;}else{h;i;j;}
 if(SC==0){Obj*o;o=put(v(-.5f,-.38f,-1.5f),v(0,0,0),.35f,1,1,1);o=put(v(2.7f,-.45f,-4.2f),v(0,0,0),-.3f,1,1,.8f);o=put(v(-3.9f,-.42f,-4.8f),v(0,0,0),.7f,1,1,0);o=put(v(.8f,-.42f,-8.2f),v(0,0,0),.1f,1,1,.7f);o=put(v(5.8f,-.4f,-8.5f),v(0,0,0),-.5f,1,1,.5f);o=put(v(-6.5f,-.4f,-10),v(0,0,0),.3f,1,1,.6f);
  put(v(1.5f,-.3f,-2.6f),v(0,0,0),.4f,1.15f,6,.3f);put(v(-2.4f,-.3f,-3.1f),v(0,0,0),2.7f,1.35f,6,1);put(v(4.4f,-.3f,-6),v(0,0,0),1.2f,1.5f,6,2);put(v(-5.2f,-.3f,-7),v(0,0,0),.2f,1.6f,6,3);put(v(-1,-.3f,-10),v(0,0,0),3.4f,1.6f,6,.5f);
  put(v(1.25f,.03f,1.3f),v(0,0,0),0,1,8,.12f);put(v(-.7f,.01f,1.9f),v(0,0,0),.5f,1,9,.05f);put(v(2.2f,.02f,.2f),v(0,0,0),1.7f,1,9,-.04f);put(v(.35f,.04f,2.5f),v(0,0,0),0,1,10,0);
  C3(ro=v(.6f,.95f,5.4f),ta=v(.35f,1.05f,-2),fov=2.3f,ro=v(1.7f,.55f,3.6f),ta=v(1.15f,.28f,0),fov=1.9f,ro=v(-3.4f,1.5f,3.0f),ta=v(-1.2f,1.05f,-3),fov=1.7f)}
 else if(SC==1){for(int i=0;i<74;i++){F a=rnd()*6.28f,r=.35f+1.45f*sqrtf(rnd()),z=1.8f-14*rnd();if(z>.2f&&r<.9f)r+=.7f;Obj*o=put(v(r*cosf(a),r*sinf(a),z),v(0,0,0),rnd()*6,.30f+.12f*rnd(),51,rnd()*6);if(i%6==1){o->m=52;o->s=.26f+.12f*rnd();}}put(v(.55f,.05f,.9f),v(0,0,0),.4f,.62f,52,1);
  C3(ro=v(-.35f,.2f,4.2f),ta=v(.2f,.0f,-4),fov=1.35f,ro=v(-.5f,.35f,3.0f),ta=v(.35f,.05f,.4f),fov=1.6f,ro=v(.9f,-.7f,2.2f),ta=v(-.5f,.4f,-4),fov=1.3f)}
 else if(SC==2){put(v(1.75f,.08f,.75f),v(0,0,0),0,1,70,1);put(v(2.55f,.08f,-.1f),v(0,0,0),0,1,70,.2f);put(v(-.75f,.08f,1.25f),v(0,0,0),0,1,70,.3f);put(v(-1.35f,0,.1f),v(0,0,0),0,1,73,1);put(v(-1.95f,0,-.75f),v(0,0,0),0,1,73,2);put(v(1.9f,0,-1.35f),v(0,0,0),.25f,1,76,0);
  C3(ro=v(.2f,1.75f,6.2f),ta=v(.32f,.88f,0),fov=3.25f,ro=v(2.6f,2.0f,3.6f),ta=v(1.6f,.10f,.25f),fov=1.9f,ro=v(-2.9f,1.3f,3.7f),ta=v(-.55f,.72f,.1f),fov=2.35f)}
 else if(SC==3){put(v(.55f,1.5f,.4f),v(0,0,0),.5f,1.0f,30,.4f);put(v(-1.15f,1.5f,-.6f),v(0,0,0),-.6f,.95f,30,1.5f);put(v(1.9f,1.5f,-1.3f),v(0,0,0),1.5f,1,30,2.6f);put(v(-.35f,1.5f,-2.3f),v(0,0,0),.2f,1,30,3.4f);put(v(-2.4f,1.5f,-2.6f),v(0,0,0),2,1,30,.9f);put(v(3.1f,1.5f,-3),v(0,0,0),1,1,30,0);put(v(1.1f,1.5f,-4),v(0,0,0),2.6f,1,30,1);put(v(-1.6f,1.5f,-4.6f),v(0,0,0),.8f,1,30,2);put(v(-.35f,1.5f,.55f),v(0,0,0),.4f,.72f,34,0);put(v(2.6f,1.5f,-.4f),v(0,0,0),2.4f,.7f,34,0);put(v(-3.3f,1.5f,-1.6f),v(0,0,0),1,.75f,34,0);
  C3(ro=v(.25f,.25f,4.1f),ta=v(.3f,.55f,0),fov=2.45f,ro=v(1.3f,-.35f,2.5f),ta=v(.62f,.1f,.3f),fov=1.9f,ro=v(-.6f,-1.5f,2.9f),ta=v(-.1f,.75f,-.6f),fov=2.1f)}
 else if(SC==4){C3(ro=v(7.5f,8.2f,9.5f),ta=v(.2f,.2f,.4f),fov=2.5f,ro=v(4.6f,2.6f,6.2f),ta=v(.9f,.9f,.6f),fov=2.0f,ro=v(-7.6f,4.6f,7.6f),ta=v(-.4f,.5f,0),fov=2.4f)}
 else if(SC==5){put(v(0,1.75f,.05f),v(0,.72f,-.05f),.10f,.10f,90,0);for(int s=-1;s<=1;s+=2)cabang(v(0,.72f,-.05f),nrm(v(s*.85f,-.55f,.05f)),.44f,.075f,6);for(int i=0;i<13;i++)put(v((i%3?-1:1)*(.45f+.6f*rnd()),-.85f+1.7f*rnd(),(rnd()-.5f)*.5f),v(0,0,0),0,.13f+.17f*rnd(),91,0);
  C3(ro=v(0,.05f,5.4f),ta=v(0,.0f,0),fov=3.0f,ro=v(1.8f,.4f,4.6f),ta=v(-.35f,.1f,0),fov=3.3f,ro=v(-2.6f,-.3f,4.3f),ta=v(.25f,.0f,0),fov=3.1f)}
 else if(SC==6){put(v(.1f,0,0),v(0,0,0),.05f,1,10,1.2f);put(v(-1.25f,0,-1.5f),v(0,0,0),-.15f,0,10,2.4f);put(v(1.5f,0,-1.9f),v(0,0,0),.2f,1,10,4.2f);put(v(-2.7f,0,-3.6f),v(0,0,0),-.1f,0,10,1);put(v(2.9f,0,-4.2f),v(0,0,0),.1f,0,10,5);
  C3(ro=v(-.25f,.80f,4.5f),ta=v(.08f,1.02f,0),fov=3.1f,ro=v(.55f,1.5f,2.1f),ta=v(.05f,1.52f,0),fov=1.9f,ro=v(-2.6f,.6f,3.2f),ta=v(-.1f,1.05f,-.5f),fov=2.4f)}
 else {put(v(-.1f,.0f,.35f),v(0,0,0),-.25f,1,20,0);put(v(-2.3f,0,-1.1f),v(0,0,0),.5f,.85f,20,2);put(v(2.5f,0,-1.0f),v(0,0,0),3.5f,.8f,20,1);put(v(1.55f,.12f,.45f),v(0,0,0),.4f,1,24,1.5f);put(v(-1.35f,.13f,.55f),v(0,0,0),1.2f,0,24,1.5f);put(v(-3.2f,.35f,-1.8f),v(0,0,0),0,.6f,25,0);put(v(-4.0f,.3f,-1.0f),v(0,0,0),0,.5f,25,0);put(v(3.9f,.35f,-1.7f),v(0,0,0),0,.55f,25,0);
  C3(ro=v(.9f,.62f,4.4f),ta=v(.05f,.42f,.2f),fov=2.85f,ro=v(2.5f,.45f,2.1f),ta=v(.45f,.42f,.3f),fov=2.0f,ro=v(-2.6f,1.0f,3.7f),ta=v(-.3f,.40f,0),fov=2.4f)}
 V f=nrm(sub(ta,ro)),r=nrm(cross(f,v(0,1,0))),u=cross(r,f);unsigned char*o=malloc(W*Hh*3);
 V*B1=malloc(sizeof(V)*W*Hh);
 #define SAMP(XX,YY,Q) {F a=(2*(XX)-W)/(W*.62f),b=-(2*(YY)-Hh)/(W*.62f);V rd=nrm(add(mul(f,fov),add(mul(r,a),mul(u,b))));F t;V q=SC==5?xray(ro,rd):warna(ro,rd,0,&t);\
  if(SC==0){for(int k=0;k<3;k++){F sc=26+22*k;F X=a*sc+b*2.2f,Y=b*(2.2f+k)+hs((int)floorf(X),k,4)*9;F l=hs((int)floorf(X),(int)floorf(Y),k);F fx=fabsf(X-floorf(X)-.5f);if(l>.80f)q=add(q,mul(v(.20f,.26f,.32f),(1-ss(0,.09f,fx))*.26f/(1+k*.3f)));}}\
  if(SC==2||SC==4){q=v(cl(q.x,0,1),cl(q.y,0,1),cl(q.z,0,1));}else{q=mul(q,1.25f);q=v(cl(q.x*(2.51f*q.x+.03f)/(q.x*(2.43f*q.x+.59f)+.14f),0,1),cl(q.y*(2.51f*q.y+.03f)/(q.y*(2.43f*q.y+.59f)+.14f),0,1),cl(q.z*(2.51f*q.z+.03f)/(q.z*(2.43f*q.z+.59f)+.14f),0,1));}Q=q;}
 #pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<Hh;y++)for(int x=0;x<W;x++)SAMP(x+.3f,y+.3f,B1[y*W+x]);
 #pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<Hh;y++)for(int x=0;x<W;x++){V s=B1[y*W+x];F kn=0;for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){int X=x+i,Y=y+j;if(X<0||Y<0||X>=W||Y>=Hh)continue;V d=sub(B1[Y*W+X],s);kn=mx(kn,mx(fabsf(sqrtf(mx(B1[Y*W+X].x,0))-sqrtf(mx(s.x,0))),mx(fabsf(sqrtf(mx(B1[Y*W+X].y,0))-sqrtf(mx(s.y,0))),fabsf(sqrtf(mx(B1[Y*W+X].z,0))-sqrtf(mx(s.z,0))))));}
  if(AA>1&&kn>.06f){V zz;SAMP(x+.8f,y+.3f,zz);s=add(s,zz);SAMP(x+.3f,y+.8f,zz);s=add(s,zz);SAMP(x+.8f,y+.8f,zz);s=add(s,zz);s=mul(s,.25f);}
  unsigned char*P=o+3*(y*W+x);F gn=(SC==2||SC==4)?0:(hs(x,y,9)-.5f)*.018f;P[0]=255*cl(powf(mx(s.x,0),.4545f)+gn,0,1);P[1]=255*cl(powf(mx(s.y,0),.4545f)+gn,0,1);P[2]=255*cl(powf(mx(s.z,0),.4545f)+gn,0,1);}
 printf("P6\n%d %d\n255\n",W,Hh);fwrite(o,1,W*Hh*3,stdout);}
