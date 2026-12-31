// Adegan 3D untuk poster lokaliti denggi. Guna: poster <adegan> <lebar> <tinggi> <aa> > fail.ppm  (perlu adegan.c dalam folder sama)
// 0 fogging malam, 1 fogging pagi, 2 gotong-royong, 3 kutip sampah, 4 pesakit drip, 5 botol drip, 6 wabak, 7 orang dijangkiti, 8 bekas air, 9 periksa bekas, 10 ambulans, 11 serbuan nyamuk
#define main main0
#define map map0
#define langit langit0
#define warna warna0
#define N N0
#define shadow shadow0
#define ao ao0
#include "adegan.c"
#undef main
#undef map
#undef langit
#undef warna
#undef N
#undef shadow
#undef ao
#undef SAMP
int Q; // adegan semasa
enum{KULIT=100,CAT,KILAT,NYALA,RUMPUT,JALAN,LANTAI,AIR,BEG,SKRIN,KACA,SELIMUT,BELANG,SAYAP,TANAH,KAIN,DINDING};
enum{PUTIH,HITAM,MERAH,BIRU,HIJAU,KUNING,JINGGA,UNGU,PERANG,KELABU,NAVY,PINK,TEAL,KRIM,HIJAUTUA,PERAK,HANGAT,BMERAH,BBIRU};
static const F PAL[][3]={{.82,.83,.84},{.016,.016,.019},{.62,.03,.03},{.04,.17,.52},{.08,.36,.10},{.85,.52,.05},{.82,.26,.03},{.26,.09,.40},{.17,.085,.04},{.22,.23,.25},{.03,.05,.12},{.75,.24,.34},{.03,.36,.38},{.74,.64,.48},{.02,.09,.035},{.45,.47,.50},{4.6,2.6,1.0},{7,.35,.2},{.4,1.2,8}};
typedef struct{V pos;F yaw,s;V hp,nk,hd,sh[2],el[2],h[2],kn[2],f[2],up;int bj,sl,kp,al,kt;}Or; Or G[16];int nG=0;
static V ik(V a,V b,F l,F m,V pole){V d=sub(b,a);F L=mn(len(d),(l+m)*.999f);d=nrm(d);F x=(l*l-m*m+L*L)/(2*L),h=sqrtf(mx(l*l-x*x,0));V q=sub(pole,mul(d,dot(pole,d)));return add(a,add(mul(d,x),mul(nrm(q),h)));}
static V hu(V a,V b,F L){V d=sub(b,a);F l=len(d);return l>L?add(a,mul(d,L/l)):b;}
// bj baju, sl seluar, kp kepala 0 rambut 1 tudung 2 topi 3 topi+pelitup, al alat 0 tiada 1 fogger 2 penyapu 3 beg 4 lampu suluh
static Or*org(V pos,F yaw,F s,F hy,F lean,V hr,V hl,V fr,V fl,int bj,int sl,int kp,int al){Or*o=&G[nG++];*o=(Or){pos,yaw,s};o->hp=v(0,hy,0);o->up=v(0,cosf(lean),sinf(lean));o->nk=add(o->hp,mul(o->up,.56f));o->hd=add(o->nk,add(mul(o->up,.17f),v(0,.02f,.035f)));V H[2]={hl,hr},Ft[2]={fl,fr};for(int i=0;i<2;i++){F sg=i?1:-1;o->sh[i]=add(o->nk,add(mul(o->up,-.075f),v(sg*.185f,0,0)));o->h[i]=hu(o->sh[i],H[i],.54f);o->el[i]=ik(o->sh[i],o->h[i],.28f,.27f,v(sg*.6f,-.7f,-.5f));V hp=add(o->hp,v(sg*.095f,-.02f,0));o->f[i]=hu(hp,Ft[i],.83f);o->kn[i]=ik(hp,o->f[i],.42f,.42f,v(sg*.15f,.1f,1));}o->bj=bj;o->sl=sl;o->kp=kp;o->al=al;o->kt=0;return o;}
I V kd(Or*o,V p){return mul(ry(sub(p,o->pos),o->yaw),1/o->s);} I V kw(Or*o,V q){return add(o->pos,ry(mul(q,o->s),-o->yaw));}
static void insan(Hit*H,V P,Or*o){V p=kd(o,P);F bb=len(sub(p,v(0,.85f,.15f)))-1.35f;if(bb>.35f){U(H,bb*o->s,CAT,HITAM);return;}Hit h={1e9,0,0};
 F lp=.010f*(noise(v(p.x*9,p.y*15,p.z*9))-.5f);
 V q=v(p.x*.74f,p.y,p.z),a=add(o->hp,mul(o->up,-.03f)),b=add(o->nk,mul(o->up,-.13f));F d=cap(q,a,b,.128f,.142f);d=smin(d,cap(p,o->sh[0],o->sh[1],.072f,.072f),.07f);for(int i=0;i<2;i++){V m=mix(o->sh[i],o->el[i],.78f);d=smin(d,cap(p,o->sh[i],m,.074f,.071f),.045f);}
 if(o->kp==3||o->kp==1)for(int i=0;i<2;i++)d=smin(d,smin(cap(p,o->sh[i],o->el[i],.070f,.062f),cap(p,o->el[i],mix(o->el[i],o->h[i],.88f),.060f,.050f),.03f),.03f);
 U(&h,(d+lp)*.85f,KAIN,o->bj);
 F s=9;for(int i=0;i<2;i++){V hp=add(o->hp,v((i?1:-1)*.09f,-.02f,0)),ak=add(o->f[i],v(0,.075f,-.01f));s=smin(s,cap(p,hp,o->kn[i],.102f,.074f),.05f);s=smin(s,cap(p,o->kn[i],ak,.074f,.056f),.03f);V k=sub(p,add(o->f[i],v(0,.045f,.055f)));U(&h,smin(ell(k,v(.050f,.05f,.13f)),box(add(k,v(0,.028f,0)),v(.05f,.015f,.13f),.01f),.02f),CAT,o->kp==3?KUNING:HITAM);}
 U(&h,(s+lp)*.9f,KAIN,o->sl);
 for(int i=0;i<2;i++){U(&h,cap(p,o->el[i],o->h[i],.043f,.031f),KULIT,o->kt);U(&h,cap(p,mix(o->el[i],o->h[i],.96f),add(o->h[i],mul(nrm(sub(o->h[i],o->el[i])),.055f)),.040f,.034f),o->kp==3?CAT:KULIT,o->kp==3?HITAM:o->kt);}
 V c=sub(p,o->hd);F hd=ell(c,v(.093f,.128f,.110f));hd=smin(hd,ell(sub(c,v(0,-.065f,.022f)),v(.066f,.062f,.075f)),.035f);hd=smin(hd,len(v(c.x*1.3f,c.y+.012f,c.z-.112f))-.020f,.02f);U(&h,hd,KULIT,o->kt);U(&h,cap(p,o->nk,o->hd,.052f,.05f),KULIT,o->kt);
 V e=v(fabsf(c.x)-.036f,c.y-.014f,c.z-.098f);U(&h,ell(e,v(.013f,.010f,.012f)),KILAT,HITAM);U(&h,box(sub(e,v(0,.028f,.0f)),v(.017f,.0035f,.012f),.003f),CAT,HITAM);
 if(o->kp==0){F r=ell(sub(c,v(0,.018f,-.014f)),v(.107f,.132f,.120f));r=mx(r,-(c.y*.55f-c.z*.0f+(-c.z+.052f)*.9f+.012f));U(&h,r+.004f*sinf(c.x*160),CAT,HITAM);}
 else if(o->kp==1){F r=ell(sub(c,v(0,.0f,-.016f)),v(.118f,.146f,.134f));V sk=sub(p,add(o->nk,mul(o->up,-.06f)));r=smin(r,ell(sk,v(.205f,.17f,.155f)),.06f);r=mx(r,-ell(sub(c,v(0,-.008f,.12f)),v(.078f,.105f,.10f)));U(&h,(r+lp*.7f)*.85f,KAIN,(int)o->bj==PUTIH?TEAL:o->bj==PINK?UNGU:PINK);}
 else{F r=mx(ell(sub(c,v(0,.035f,-.008f)),v(.110f,.115f,.124f)),-(c.y-.036f));U(&h,r,KAIN,o->kp==3?JINGGA:o->bj==MERAH?NAVY:MERAH);V z=sub(c,v(0,.045f,.13f));U(&h,mx(ell(z,v(.088f,.014f,.085f)),-z.z-.03f),KAIN,o->kp==3?JINGGA:o->bj==MERAH?NAVY:MERAH);
  if(o->kp==3){U(&h,ell(sub(c,v(0,-.055f,.075f)),v(.070f,.060f,.066f)),CAT,KELABU);for(int k=-1;k<=1;k+=2){V z2=sub(c,v(k*.062f,-.066f,.108f));U(&h,len(v(z2.x,z2.y,z2.z*1.5f))-.032f,CAT,MERAH);}U(&h,ell(sub(c,v(0,.012f,.082f)),v(.080f,.030f,.040f)),KACA,0);}}
 if(o->al==1){V a1=v(.27f,.98f,-.22f),b1=v(.27f,1.0f,.22f);U(&h,cap(p,a1,b1,.075f,.075f),KILAT,PERAK);U(&h,box(sub(p,v(.27f,.86f,.02f)),v(.075f,.075f,.19f),.02f),KILAT,MERAH);U(&h,cyl(sub(p,v(.27f,1.10f,-.10f)),.05f,.05f)-.01f,KILAT,KUNING);U(&h,cap(p,v(.27f,.99f,.2f),v(.27f,.93f,1.10f),.048f,.040f),KILAT,PERAK);for(int i=0;i<4;i++){V r=sub(p,v(.27f,.975f-.017f*i,.42f+.17f*i));U(&h,mx(sqrtf(r.x*r.x+r.y*r.y)-.062f,fabsf(r.z)-.012f),KILAT,PERAK);}U(&h,cap(p,v(.27f,.93f,1.08f),v(.27f,.925f,1.17f),.052f,.062f),CAT,HITAM);U(&h,cap(p,add(o->sh[0],v(.05f,.07f,.05f)),v(.25f,1.02f,.12f),.016f,.016f),CAT,HITAM);
  U(&h,mx(fabsf(p.y-1.12f)-.028f,(cap(q,a,b,.128f,.142f)-.012f)),NYALA+0,PUTIH);}
 if(o->al==2){V a1=add(o->h[1],mul(nrm(sub(o->h[1],o->h[0])),.30f)),dr=nrm(sub(o->h[0],o->h[1]));V b1=add(o->h[0],mul(dr,mx((o->h[0].y-.30f)/mx(-dr.y,.2f),.1f)));U(&h,cap(p,a1,b1,.015f,.015f),CAT,PERANG);V t=sub(p,b1);F y=cl(-t.y/.30f,0,1);V m=add(b1,mul(dr,.30f*y/mx(-dr.y,.3f)));F br=box(v(p.x-m.x,p.y-(b1.y-.15f),p.z-m.z),v(.05f+.13f*y,.15f,.03f+.03f*y),.01f);U(&h,(br+.008f*sinf(p.x*130))*.6f,CAT,KUNING);}
 if(o->al==3){V t=sub(p,add(o->h[1],v(.02f,-.33f,.05f)));F r=ell(t,v(.20f,.27f,.19f));r=smin(r,cap(t,v(0,.1f,0),v(0,.33f,0),.10f,.025f),.07f);r+=.028f*(noise(mul(p,11))-.5f)+.010f*sinf(atan2f(t.z,t.x)*11+p.y*8);U(&h,r*.65f,KILAT,HITAM);}
 if(o->al==4){V dr=nrm(v(0,-.75f,.62f));U(&h,cap(p,add(o->h[1],mul(dr,-.09f)),add(o->h[1],mul(dr,.10f)),.022f,.024f),KILAT,HITAM);U(&h,cap(p,add(o->h[1],mul(dr,.10f)),add(o->h[1],mul(dr,.15f)),.032f,.038f),KILAT,PERAK);U(&h,len(sub(p,add(o->h[1],mul(dr,.17f))))-.026f,NYALA,HANGAT);}
 if(h.d*o->s<H->d){H->d=h.d*o->s;H->m=h.m;H->t=h.t;}}
// ---- prop ----
enum{TONG=200,BEGSAMPAH,TAYAR,PASU,BOTOL,TIN,BALDI,POKOK,RUMAH,KATIL,TIANG,MONITOR,VAN,NYAMUK,KAMPUNG,PAGAR,RUMPAI};
static F bulatT(V p,F r1,F r2,F h){F y=cl(p.y/h,0,1);return mx(sqrtf(p.x*p.x+p.z*p.z)-mixf(r1,r2,y),mx(-p.y,p.y-h))*.95f;}
static void nyamuk(Hit*h,V p,F t){F bb=len(sub(p,v(.25f,-.1f,0)))-1.35f;if(bb>.4f){U(h,bb,CAT,HITAM);return;}F d=ell(p,v(.30f,.24f,.21f));U(h,d+.006f*noise(mul(p,40)),BELANG,.1f);U(h,len(sub(p,v(-.37f,-.10f,0)))-.115f,BELANG,.1f);U(h,len(v(p.x+.40f,p.y+.08f,fabsf(p.z)-.07f))-.082f,KILAT,MERAH);U(h,cap(p,v(-.45f,-.16f,0),v(-.80f,-.60f,0),.020f,.010f),CAT,HITAM);
 {V a=v(.2f,-.04f,0),b=v(1.12f,-.30f,0),ba=sub(b,a);F u=cl(dot(sub(p,a),ba)/dot(ba,ba),0,1);V c=add(a,mul(ba,u));c.y+=.10f*sinf(u*3.14f);F r=mixf(.13f,.06f,u)+.045f*sinf(u*3.14f);U(h,(len(sub(p,c))-r)*.8f,BELANG,10+u*7);}
 for(int s=-1;s<=1;s+=2)for(int i=0;i<3;i++){V a=v(-.10f+.12f*i,-.15f,s*.12f),k=v(-.45f+.50f*i,.22f+.10f*i-.02f*t,s*(.50f+.1f*i)),f=v(-.62f+.80f*i,-.52f-.05f*i,s*(.70f+.05f*i)),g=v(-.70f+1.02f*i,-.92f+(i==2?.55f:0),s*(.74f));V S[4]={a,k,f,g};for(int j=0;j<3;j++){V pa=sub(p,S[j]),ba=sub(S[j+1],S[j]);F u=cl(dot(pa,ba)/dot(ba,ba),0,1);U(h,len(sub(pa,mul(ba,u)))-mixf(.027f-.007f*j,.020f-.006f*j,u),BELANG,20+j*2+u*2);}
  if(i==0){V w=sub(p,v(.02f,.20f,s*.10f));w=ry(w,s*.75f);w=rz(w,-.55f-.12f*t);w=rx(w,s*.35f);w.x-=.62f;U(h,mx(ell(w,v(.64f,.03f,.17f)),fabsf(w.y)-.006f)*.8f,SAYAP,w.x*3+w.z*20);}
  U(h,cap(p,v(-.44f,-.02f,s*.05f),v(-.80f,.10f,s*.22f),.011f,.005f),CAT,HITAM);}}
static void prop(Hit*H,V P,Obj*o){V p=mul(ry(sub(P,o->a),o->r),1/o->s);static const F BR[]={1.1,.7,.8,.8,.7,.5,.8,2.7,2.6,2.2,1.7,.9,2.6,9,2.6,3,1};int m=o->m;Hit h={1e9,0,0};
 if(m==NYAMUK){nyamuk(&h,rz(p,o->t),o->b.x);}else if(m==KAMPUNG)rumah(&h,p,o->t);else{F cy=m==POKOK?1.9f:m==RUMAH||m==VAN||m==TIANG?1.0f:.35f;F bb=len(sub(p,v(0,cy,0)))-BR[m-200];if(bb>.4f){U(H,bb*o->s,CAT,HITAM);return;}
 int c=o->t;switch(m){
 case TONG:{V b=v(p.x*(1.12f-.12f*p.y),p.y-.48f,p.z*(1.12f-.12f*p.y));U(&h,box(b,v(.29f,.40f,.27f),.04f)*.85f,KILAT,c);U(&h,box(sub(p,v(0,.93f,-.0f)),v(.33f,.035f,.32f),.025f),KILAT,c);U(&h,cyl(rz(v(fabsf(p.x)-.25f,p.y-.10f,p.z+.24f),1.57f),.10f,.035f),CAT,HITAM);break;}
 case BEGSAMPAH:{F r=smin(ell(sub(p,v(0,.27f,0)),v(.33f,.30f,.30f)),cap(p,v(0,.5f,0),v(.02f,.70f,0),.08f,.03f),.12f);r+=.035f*(noise(mul(p,8))-.5f)+.012f*sinf(atan2f(p.z,p.x)*12+p.y*6);U(&h,r*.65f,KILAT,c);break;}
 case TAYAR:{V q=sub(p,v(0,.13f,0));F a=atan2f(q.z,q.x),rr=sqrtf(q.x*q.x+q.z*q.z);F d=box(v(rr-.42f,q.y,0),v(.115f,.13f,1),.055f);d=mx(d,-box(v(rr-.33f,q.y-.03f,0),v(.09f,.085f,1),.03f));d+=.010f*(sinf(a*56+q.y*22)>0?1:0)*ss(.49f,.52f,rr);U(&h,d*.7f,CAT,HITAM);U(&h,mx(fabsf(q.y-.025f)-.006f,rr-.40f),AIR,0);break;}
 case PASU:{F d=bulatT(p,.20f,.31f,.46f);d=mx(d,-bulatT(sub(p,v(0,.05f,0)),.17f,.275f,.50f));U(&h,d,CAT,c);F r=sqrtf(p.x*p.x+p.z*p.z)-.315f;U(&h,mx(fabsf(r)-.028f,fabsf(p.y-.44f)-.035f)-.008f,CAT,c);U(&h,mx(fabsf(p.y-.36f)-.006f,r+.05f),AIR,0);break;}
 case BOTOL:{V q=rz(sub(p,v(0,.115f,0)),1.5708f);F d=cyl(q,.105f,.26f)-.01f;d=smin(d,cap(q,v(0,.25f,0),v(0,.40f,0),.085f,.030f),.03f);d+=.006f*sinf(q.y*70);U(&h,d*.85f,KILAT,c);U(&h,cyl(sub(q,v(0,.45f,0)),.036f,.03f),KILAT,BIRU);break;}
 case TIN:{F r=sqrtf(p.x*p.x+p.z*p.z);F d=mx(r-.17f,mx(-p.y,p.y-.40f));d=mx(d,-mx(r-.158f,.05f-p.y));d+=.006f*sinf(p.y*80);U(&h,d*.8f,KILAT,fabsf(p.y-.2f)<.11f?c:PERAK);U(&h,mx(fabsf(p.y-.33f)-.006f,r-.16f),AIR,0);break;}
 case BALDI:{F d=bulatT(p,.24f,.33f,.52f);d=mx(d,-bulatT(sub(p,v(0,.04f,0)),.225f,.31f,.56f));U(&h,d,KILAT,c);F r=sqrtf(p.x*p.x+p.z*p.z);U(&h,mx(fabsf(r-.335f)-.016f,fabsf(p.y-.51f)-.018f)-.005f,KILAT,c);U(&h,mx(fabsf(p.y-.43f)-.006f,r-.31f),AIR,0);V q=rx(sub(p,v(0,.5f,0)),1.15f);U(&h,mx(tor(rx(q,1.5708f),.345f,.010f),-q.y),KILAT,PERAK);break;}
 case POKOK:{U(&h,smin(cap(p,v(0,-.1f,0),v(.08f,1.4f,0),.14f,.09f),cap(p,v(.06f,1.2f,0),v(-.4f,1.9f,.1f),.07f,.05f),.06f),CAT,PERANG);F d=9;for(int i=0;i<7;i++){V c2=v(1.0f*cosf(i*2.4f)*(i?.75f:0),2.35f+.42f*sinf(i*1.9f),.85f*sinf(i*2.4f)*(i?.8f:0));d=smin(d,len(sub(p,c2))-.66f,.18f);}d+=.30f*(fbm(mul(p,3.4f))-.5f)+.10f*(noise(mul(p,13))-.5f);U(&h,d*.6f,RUMPUT,1);break;}
 case RUMAH:{U(&h,box(sub(p,v(0,.62f,0)),v(1.35f,.62f,.9f),.02f),CAT,c);V g=sub(p,v(0,1.24f,0));F rf=mx(fabsf(g.z)*.46f+g.y*.888f-.52f,mx(-g.y-.05f,fabsf(g.x)-1.52f));U(&h,(rf+.010f*sinf(p.x*40))*.85f,CAT,o->b.x>0?(int)o->b.x:MERAH);U(&h,box(sub(p,v(-.35f,.48f,.91f)),v(.20f,.45f,.02f),.005f),CAT,PERANG);for(int i=0;i<2;i++){V w=sub(p,v(i?.62f:-.95f,.68f,.91f));U(&h,box(w,v(i?.38f:.22f,.25f,.022f),.004f),o->b.y>0?NYALA:KACA,o->b.y>0?HANGAT:0);U(&h,mn(box(v(w.x,w.y,w.z-.01f),v(.016f,.25f,.025f),0),box(v(w.x,w.y,w.z-.01f),v(i?.38f:.22f,.014f,.025f),0)),CAT,PUTIH);}break;}
 case PAGAR:{F x=p.x-roundf(cl(p.x/.28f,-9,9))*.28f;V q=v(x,p.y-.34f,p.z);F d=box(q,v(.085f,.34f,.02f),.01f);U(&h,mx(d,(p.y+fabsf(x)*.9f)-.70f)*.8f,CAT,c);U(&h,box(v(p.x,fabsf(p.y-.34f)-.17f,p.z+.035f),v(2.6f,.035f,.018f),.005f),CAT,c);break;}
 case RUMPAI:{for(int i=0;i<9;i++){F a=i*2.4f;V b=v(.10f*cosf(a),0,.10f*sinf(a));U(&h,cap(p,b,add(b,v(.17f*cosf(a),.30f+.1f*(i%3),.17f*sinf(a))),.013f,.002f),RUMPUT,1);}break;}
 case KATIL:{U(&h,box(sub(p,v(0,.52f,0)),v(1.12f,.05f,.48f),.03f),KILAT,PERAK);V mt=sub(p,v(0,.66f,0));F lift=ss(.15f,-1.1f,p.x)*.30f;U(&h,box(sub(mt,v(0,lift,0)),v(1.08f,.10f,.45f),.07f)*.8f,CAT,PUTIH);
   U(&h,box(sub(p,v(-1.17f,.80f,0)),v(.035f,.40f,.50f),.03f),KILAT,KRIM);U(&h,box(sub(p,v(1.17f,.62f,0)),v(.035f,.26f,.50f),.03f),KILAT,KRIM);for(int i=0;i<4;i++){V l=v(fabsf(p.x)-1.0f,p.y,fabsf(p.z)-.40f);U(&h,cap(l,v(0,.08f,0),v(0,.5f,0),.025f,.025f),KILAT,PERAK);U(&h,len(l)-.07f,CAT,HITAM);}
   for(int k=0;k<2;k++){V r=sub(p,v(.0f,.86f+.10f*k,.52f));U(&h,cap(r,v(-.55f,0,0),v(.28f,0,0),.016f,.016f),KILAT,PERAK);}for(int k=0;k<4;k++)U(&h,cap(p,v(-.55f+.277f*k,.6f,.52f),v(-.55f+.277f*k,.96f,.52f),.013f,.013f),KILAT,PERAK);
   U(&h,box(rz(sub(p,v(-.82f,1.11f,0)),-.25f),v(.24f,.085f,.34f),.08f),CAT,PUTIH);
   {V c2=rz(sub(p,v(-.74f,1.29f,.02f)),.55f);c2=v(c2.z,c2.x*-1,c2.y);F hd=ell(c2,v(.10f,.135f,.118f));hd=smin(hd,ell(sub(c2,v(0,-.07f,.025f)),v(.07f,.065f,.078f)),.035f);hd=smin(hd,len(sub(c2,v(0,-.012f,.118f)))-.018f,.022f);U(&h,hd,KULIT,0);F r=mx(ell(sub(c2,v(0,.02f,-.012f)),v(.114f,.140f,.126f)),-(c2.y*.6f-c2.z+.055f));U(&h,r,CAT,HITAM);V e=v(fabsf(c2.x)-.037f,c2.y-.012f,c2.z-.108f);U(&h,ell(e,v(.019f,.004f,.010f)),CAT,HITAM);U(&h,ell(sub(c2,v(0,-.075f,.098f)),v(.026f,.006f,.012f)),CAT,MERAH);}
   {F d=cap(v(p.x,p.y,p.z*.62f),v(-.52f,1.05f,0),v(-.05f,.80f,0),.135f,.15f);U(&h,smin(d,cap(p,v(-.66f,1.17f,0),v(-.5f,1.08f,0),.055f,.07f),.04f),KAIN,TEAL);U(&h,cap(p,v(-.45f,1.06f,.26f),v(-.18f,.92f,.36f),.062f,.05f),KAIN,TEAL);U(&h,cap(p,v(-.18f,.92f,.36f),v(.16f,.93f,.30f),.043f,.032f),KULIT,0);U(&h,ell(sub(p,v(.23f,.93f,.29f)),v(.075f,.028f,.045f)),KULIT,0);U(&h,box(sub(p,v(.09f,.965f,.31f)),v(.045f,.012f,.045f),.01f),CAT,PUTIH);}
   {F y=.80f+.13f*expf(-6*p.z*p.z)*ss(1.05f,.6f,p.x)+.10f*expf(-30*(p.x-.45f)*(p.x-.45f))*expf(-9*p.z*p.z)+.05f*(fbm(v(p.x*3.2f,1,p.z*4.5f))-.5f);F e=mx(fabsf(p.x-.50f)-.60f,fabsf(p.z)-.49f);F d=mx(p.y-y,mx(e,.50f-p.y));U(&h,d*.62f-.012f,SELIMUT,0);}break;}
 case TIANG:{U(&h,cap(p,v(0,.05f,0),v(0,2.0f,0),.018f,.014f),KILAT,PERAK);for(int i=0;i<5;i++){F a=i*1.2566f;U(&h,cap(p,v(0,.10f,0),v(.28f*cosf(a),.05f,.28f*sinf(a)),.017f,.014f),KILAT,PERAK);U(&h,len(sub(p,v(.28f*cosf(a),.035f,.28f*sinf(a))))-.035f,CAT,HITAM);}U(&h,cap(p,v(-.20f,2.0f,0),v(.20f,2.0f,0),.012f,.012f),KILAT,PERAK);
   V b=sub(p,v(.17f,1.70f,.02f));F w=.115f-.03f*ss(.10f,.2f,fabsf(b.y));U(&h,box(b,v(w,.20f,.038f),.034f)*.8f,BEG,b.y);U(&h,cap(b,v(0,.2f,0),v(0,.29f,0),.012f,.010f),KILAT,PERAK);U(&h,box(sub(b,v(0,.02f,.039f)),v(.062f,.085f,.003f),.002f),CAT,PUTIH);U(&h,box(sub(b,v(0,.055f,.043f)),v(.045f,.014f,.002f),0),CAT,MERAH);for(int k=0;k<3;k++)U(&h,box(sub(b,v(-.01f,.015f-.022f*k,.043f)),v(.035f,.004f,.002f),0),CAT,KELABU);U(&h,cap(b,v(0,-.2f,0),v(0,-.25f,0),.014f,.014f),KILAT,BIRU);U(&h,cap(b,v(0,-.27f,0),v(0,-.36f,0),.023f,.021f),BEG,-.09f);
   V a=v(.17f,1.33f,.02f);for(int i=1;i<=10;i++){F u=i/10.f;V c3=v(mixf(.17f,o->b.x,u),1.33f+(o->b.y-1.33f)*u-.38f*sinf(u*3.14f)*(1-u*.4f),mixf(.02f,o->b.z,u));U(&h,cap(p,a,c3,.0085f,.0085f),BEG,-.19f);a=c3;}break;}
 case MONITOR:{U(&h,box(sub(p,v(0,.42f,0)),v(.40f,.29f,.05f),.035f),KILAT,NAVY);U(&h,box(sub(p,v(0,.44f,.05f)),v(.35f,.225f,.006f),.004f),SKRIN,0);U(&h,cap(p,v(0,.12f,-.02f),v(0,-1.1f,-.02f),.025f,.025f),KILAT,PERAK);break;}
 case VAN:{V b=sub(p,v(0,.98f,0));F d=box(sub(b,v(-.35f,.06f,0)),v(1.45f,.78f,.74f),.11f);F cb=box(sub(b,v(1.30f,-.30f,0)),v(.72f,.42f,.72f),.12f);V w=rz(sub(b,v(1.13f,.16f,0)),.80f);cb=smin(cb,mx(box(w,v(.62f,.50f,.68f),.08f),-9),.10f);d=smin(d,cb,.05f);for(int s=0;s<2;s++){V k=sub(p,v(s?1.22f:-1.05f,.32f,0));F r=sqrtf(k.x*k.x+k.y*k.y);d=mx(d,-mx(r-.37f,.45f-fabsf(k.z)));U(&h,mx(r-.31f,fabsf(fabsf(k.z)-.62f)-.10f)-.012f,CAT,HITAM);U(&h,mx(r-.17f,fabsf(fabsf(k.z)-.65f)-.10f)-.008f,KILAT,PERAK);}
   int mt=KILAT,cl_=PUTIH;if(fabsf(p.y-.93f)<.085f)cl_=MERAH;else if(fabsf(p.y-.78f)<.022f)cl_=BIRU;U(&h,d*.8f,mt,cl_);
   U(&h,box(sub(p,v(.92f,1.36f,0)),v(.27f,.21f,.722f),.05f),KACA,0);U(&h,box(sub(p,v(-.05f,1.38f,0)),v(.36f,.20f,.746f),.03f),KACA,0);U(&h,box(rz(sub(p,v(1.66f,1.34f,0)),-.77f),v(.03f,.33f,.58f),.02f),KACA,0);
   for(int s=-1;s<=1;s+=2){U(&h,box(sub(p,v(1.99f,.72f,s*.50f)),v(.05f,.09f,.15f),.03f),NYALA,HANGAT);U(&h,box(sub(p,v(.40f+s*.32f,1.92f,.25f)),v(.24f,.10f,.17f),.06f),NYALA,s>0?BMERAH:BBIRU);V c4=sub(p,v(-1.05f,1.42f,s*.745f));U(&h,mn(box(c4,v(.20f,.065f,.012f),.004f),box(c4,v(.065f,.20f,.012f),.004f)),NYALA,BMERAH);}U(&h,box(sub(p,v(2.02f,.40f,0)),v(.06f,.09f,.70f),.03f),CAT,HITAM);break;}}}
 if(h.d*o->s<H->d){H->d=h.d*o->s;H->m=h.m;H->t=h.t;}}
// ---- wabak: orang berulang ----
#define SZ 1.05f
I F jk(int i,int j){F r=sqrtf((F)i*i+j*j);if(i==0&&j==0)return 1;return hs(i,j,41)<1.15f*expf(-r*r/16.f)?1:0;}
static void pion(Hit*h,V p,F t,int id){F b=cap(p,v(0,.34f,0),v(0,.62f,0),.17f,.135f);b=smin(b,cap(p,v(-.15f,.66f,0),v(.15f,.66f,0),.075f,.075f),.06f);for(int s=-1;s<=1;s+=2){b=smin(b,cap(p,v(s*.075f,.34f,0),v(s*.09f,.06f,.0f),.08f,.065f),.03f);b=smin(b,cap(p,v(s*.215f,.64f,0),v(s*.255f,.36f,.03f),.058f,.045f),.02f);}U(h,b,t>0?NYALA+20:KAIN,t>0?1:2+id);U(h,len(sub(p,v(0,.93f,0)))-.135f,t>0?NYALA+20:KAIN,t>0?1:2+id);}
static F tan2(V p){return .05f*(fbm(v(p.x*1.4f,0,p.z*1.4f))-.5f)+.012f*(noise(v(p.x*15,0,p.z*15))-.5f);}
static Hit map(V p){Hit h={1e9,0,0};
 if(Q==4||Q==5)U(&h,p.y,LANTAI,0);else if(Q==10)U(&h,p.y,JALAN,0);else if(Q==6||Q==7)U(&h,p.y,LANTAI,1);else if(Q==11)U(&h,(p.y+.55f-tan2(p))*.8f,TANAH,0);else if(Q==8||Q==9||Q==0)U(&h,(p.y-tan2(p))*.8f,TANAH,0);else U(&h,(p.y-tan2(p))*.8f,RUMPUT,0);
 if(Q==4||Q==5){U(&h,p.z+1.75f,DINDING,0);U(&h,box(sub(p,v(1.0f,1.75f,-1.72f)),v(.85f,.75f,.03f),.01f),NYALA+21,0);U(&h,box(v(p.x-1.0f,p.y-1.75f,p.z+1.68f),v(.02f,.75f,.03f),0),CAT,PUTIH);}
 if(Q==6||Q==7){F gx=roundf(p.x/SZ),gz=roundf(p.z/SZ);for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++){int i=gx+a,j=gz+b;V c=v(i*SZ+(hs(i,j,1)-.5f)*.42f,0,j*SZ+(hs(i,j,2)-.5f)*.42f);if(Q==7&&(c.z>1.2f))continue;F t=jk(i,j);V q=ry(sub(p,c),(hs(i,j,3)-.5f)*1.6f);pion(&h,q,t,(int)(hs(i,j,8)*3));if(t>0){F r=sqrtf(q.x*q.x+q.z*q.z);U(&h,mx(fabsf(r-.36f)-.014f,fabsf(p.y-.008f)-.006f),NYALA+20,1);}}h.d=mn(h.d,.45f);}
 for(int i=0;i<nG;i++)insan(&h,p,&G[i]);for(int i=0;i<nO;i++){if(O[i].m==90){V m=mul(add(O[i].a,O[i].b),.5f);F bd=len(sub(p,m))-len(sub(O[i].b,O[i].a))*.5f-.05f;if(bd<h.d)U(&h,cap(p,O[i].a,O[i].b,O[i].r,O[i].r),(int)O[i].s,O[i].t);}else prop(&h,p,&O[i]);}
 return h;}
static V N(V p,F e){F a=map(add(p,v(e,-e,-e))).d,b=map(add(p,v(-e,-e,e))).d,c=map(add(p,v(-e,e,-e))).d,d=map(add(p,v(e,e,e))).d;return nrm(v(a-b-c+d,-a-b+c+d,-a+b-c+d));}
static F shadow(V p,V l,F m){F r=1,t=.03f;for(int i=0;i<44&&t<m;i++){F d=map(add(p,mul(l,t))).d;r=mn(r,9*d/t);if(d<.0015f)return 0;t+=cl(d,.025f,.4f);}return cl(r,0,1);}
static F ao(V p,V n){F s=0,w=1;for(int i=1;i<=4;i++){F d=.07f*i;s+=w*(d-map(add(p,mul(n,d))).d);w*=.7f;}return cl(1-1.8f*s,0,1);}
int TR;V MN; // terang (siang)
static V langit(V d){F g=ss(-.05f,.6f,d.y);
 switch(Q){
 case 0:{V c=mix(v(.10f,.05f,.06f),v(.008f,.012f,.03f),g);F m=cl(dot(d,MN),0,1);c=add(c,mul(v(1.4f,.55f,.16f),powf(m,9)*.5f));return c;}
 case 1:{V c=mix(v(.95f,.90f,.72f),v(.36f,.62f,.80f),g);F m=cl(dot(d,MN),0,1);return add(c,mul(v(1,.8f,.45f),powf(m,14)*.5f));}
 case 2:case 3:{V c=mix(Q==2?v(.86f,.94f,.98f):v(1.0f,.86f,.62f),Q==2?v(.26f,.56f,.88f):v(.98f,.60f,.26f),ss(0,.75f,d.y));F k=ss(.50f,.72f,fbm(v(d.x*3.2f+4,d.y*7,d.z*2)));return mix(c,v(1,.98f,.95f),k*.8f*ss(.02f,.2f,d.y));}
 case 6:case 7:return mul(mix(v(.16f,.012f,.014f),v(.012f,.004f,.010f),ss(-.1f,.45f,d.y)),.7f+.6f*fbm(mul(d,3)));
 case 8:return mix(v(.62f,.34f,.10f),v(.05f,.08f,.06f),ss(-.05f,.5f,d.y));
 case 9:{V c=mix(v(.025f,.05f,.075f),v(.006f,.010f,.022f),g);return c;}
 case 10:{V c=mix(v(.045f,.03f,.09f),v(.005f,.007f,.022f),g);for(int i=0;i<16;i++){V b=nrm(v(-1.3f+.18f*i,.02f+.11f*hs(i,1,1),-1));F m=len(sub(d,b)),r=.018f+.022f*hs(i,2,1);F e=ss(r,r*.82f,m);c=add(c,mul(i%3==0?v(1,.35f,.12f):i%3==1?v(.9f,.7f,.3f):v(.2f,.4f,1),e*.35f));}return c;}
 case 11:{V c=mix(v(1.1f,.30f,.10f),v(.07f,.025f,.12f),ss(-.04f,.42f,d.y));c=mix(c,v(.015f,.012f,.05f),ss(.35f,.9f,d.y));F m=dot(d,MN);c=add(c,mul(v(1.5f,1.0f,.55f),ss(.9775f,.979f,m)*(.72f+.5f*fbm(mul(sub(d,MN),18)))));c=add(c,mul(v(.7f,.28f,.12f),powf(cl(m,0,1),30)*.55f));F k=ss(.5f,.75f,fbm(v(d.x*3,d.y*13,2)));return mix(c,mul(c,.45f),k*.8f);}
 default:return v(.02f,.05f,.06f);}}
V NZ,ND;
static F asap(V p){V q=sub(p,NZ);F x=dot(q,ND);F f=0;if(x>-.02f){V ax=mul(ND,x);ax.y+=.075f*x*x*(x<3?1:3/x);F r=len(sub(q,ax)),R=.075f+.40f*powf(x,.92f);F u=r/R;if(u<1.6f){F n=fbm(v(p.x*2.1f-x*.5f,p.y*2.3f,p.z*2.1f))-.5f+.35f*(noise(mul(p,8.5f))-.5f)*ss(3,.3f,x);f=ss(1.05f,.35f,u+n*1.9f*ss(0,.7f,x))*4.2f/(.35f+x*.75f);}}
 if(p.y<1.5f){F n=fbm(v(p.x*.9f+3,p.y*1.6f,p.z*.9f));f+=ss(.42f,.75f,n)*ss(1.4f,.1f,p.y)*.40f*ss(1.2f,-1.5f,p.z);}return f;}
static V warna(V ro,V rd,int b,F*tt){F t=.02f,mxt=Q==6||Q==7?30:24;Hit h={0};int hit=0;for(int i=0;i<220&&t<mxt;i++){h=map(add(ro,mul(rd,t)));if(h.d<.0007f*(1+t)){hit=1;break;}t+=h.d;}*tt=hit?t:99;V c=langit(rd);
 if(hit){V p=add(ro,mul(rd,t)),n=N(p,.0012f*(1+t*.5f));V L=MN,K=v(1,1,1),R=v(0,0,1),rc=v(0,0,0),am=v(.05f,.05f,.05f);F smx=8;
 switch(Q){case 0:K=v(3.0f,1.35f,.45f);R=nrm(v(-.6f,.6f,.7f));rc=v(.16f,.24f,.42f);am=v(.03f,.04f,.07f);break;case 1:K=v(1.75f,1.45f,1.0f);R=nrm(v(-.5f,.6f,.7f));rc=v(.42f,.50f,.58f);am=v(.28f,.34f,.38f);break;case 2:K=v(1.55f,1.42f,1.18f);R=nrm(v(-.6f,.4f,.6f));rc=v(.16f,.22f,.30f);am=v(.34f,.42f,.50f);break;case 3:K=v(1.8f,1.25f,.72f);R=nrm(v(.5f,.5f,.7f));rc=v(.32f,.28f,.30f);am=v(.36f,.32f,.32f);break;
 case 4:case 5:K=v(.42f,.54f,.62f);R=nrm(v(-.6f,.55f,.75f));rc=v(.62f,.50f,.36f);am=v(.055f,.085f,.10f);break;case 6:case 7:K=v(.55f,.60f,.80f);R=nrm(v(0,.35f,-1));rc=v(1.2f,.16f,.10f);am=v(.035f,.035f,.055f);break;case 8:K=v(1.9f,1.30f,.62f);R=nrm(v(-.7f,.5f,.4f));rc=v(.16f,.26f,.30f);am=v(.09f,.10f,.085f);break;case 9:K=v(.16f,.24f,.36f);R=nrm(v(-.6f,.4f,-.6f));rc=v(.10f,.22f,.34f);am=v(.018f,.028f,.04f);break;case 10:K=v(.40f,.46f,.70f);R=nrm(v(-.3f,.5f,.9f));rc=v(.30f,.30f,.36f);am=v(.035f,.035f,.06f);break;case 11:K=v(1.5f,.62f,.28f);R=nrm(v(-.4f,.5f,.8f));rc=v(.12f,.11f,.24f);am=v(.05f,.035f,.07f);break;}
 V a=v(.5f,.5f,.5f),em=v(0,0,0);F sp=.12f,gl=20,rf=0,f=fbm(mul(p,4));int k=h.t;
 if(h.m==CAT||h.m==KILAT||h.m==KAIN){a=v(PAL[k][0],PAL[k][1],PAL[k][2]);if(h.m==KILAT){sp=.9f;gl=48;}else if(h.m==KAIN){a=mul(a,.82f+.36f*f);sp=.05f;}else a=mul(a,.88f+.24f*f);}
 else if(h.m==NYALA){em=v(PAL[k][0],PAL[k][1],PAL[k][2]);a=v(0,0,0);if(k==PUTIH){em=v(1.1f,1.05f,.6f);}}
 else if(h.m==NYALA+20){a=v(.5f,.02f,.02f);F fr=1-cl(-dot(rd,n),0,1);em=mul(v(1.05f,.05f,.03f),.16f+1.45f*fr*fr);sp=.6f;}
 else if(h.m==NYALA+21){F s=fabsf(p.y/.075f-floorf(p.y/.075f)-.5f);em=mul(v(.22f,.52f,.62f),(.35f+.65f*ss(.08f,.3f,s))*(.6f+.4f*p.y/2));a=v(0,0,0);}
 else if(h.m==KULIT){a=mul(v(.50f,.27f,.16f),.92f+.16f*f);sp=.25f;gl=14;em=v(.012f,.004f,.002f);}
 else if(h.m==RUMPUT){F g=noise(v(p.x*30,p.y*22,p.z*30));a=k==1?mix(v(.025f,.10f,.02f),v(.13f,.30f,.05f),g*f*1.7f):mix(v(.06f,.17f,.035f),v(.20f,.36f,.08f),g*.6f+f*.5f);sp=.05f;}
 else if(h.m==TANAH){F g=noise(mul(p,26));a=mix(v(.055f,.040f,.028f),v(.12f,.090f,.060f),f*.7f+g*.4f);if(Q==0||Q==9||Q==11)a=mix(a,v(.035f,.06f,.022f),.6f*g);F w=ss(.50f,.60f,fbm(v(p.x*.8f+2,3,p.z*.8f)));rf=(Q==8?.42f:Q==0?.25f:.20f)*w;a=mul(a,1-.45f*w);sp=.35f;}
 else if(h.m==JALAN){a=mul(v(.030f,.031f,.036f),.6f+.8f*noise(mul(p,40)));rf=.55f;sp=.3f;n=nrm(add(n,v((noise(v(p.x*7,1,p.z*7))-.5f)*.10f,0,(noise(v(p.x*7,5,p.z*7))-.5f)*.10f)));if(fabsf(p.z-1.9f)<.06f&&fmodf(p.x+50,1.6f)<.95f)a=v(.55f,.52f,.42f);}
 else if(h.m==LANTAI){if(k==1){a=v(.018f,.014f,.022f);rf=.30f;}else{F e=mn(fabsf(p.x-roundf(p.x/.7f)*.7f),fabsf(p.z-roundf(p.z/.7f)*.7f));a=mul(v(.20f,.27f,.29f),e<.006f?.5f:1);rf=.22f;}}
 else if(h.m==AIR){a=v(.012f,.022f,.018f);rf=.75f;sp=1.6f;gl=120;F r=noise(v(p.x*9,2,p.z*9));n=nrm(add(n,v((r-.5f)*.14f,0,(noise(v(p.x*9,7,p.z*9))-.5f)*.14f)));if(noise(v(p.x*34,0,p.z*34))>.83f)a=v(.16f,.12f,.04f);}
 else if(h.m==BEG){a=v(.72f,.62f,.32f);F lv=h.t<.12f?1:.0f;em=lv>0?v(.50f,.36f,.10f):v(.20f,.24f,.25f);if(h.t<-.15f)em=v(.42f,.30f,.09f);sp=1.6f;gl=70;}
 else if(h.m==SKRIN){a=v(.005f,.01f,.012f);V q=kd(&(Or){O[0].a,O[0].r,O[0].s},p);for(int i=0;i<nO;i++)if(O[i].m==MONITOR)q=mul(ry(sub(p,O[i].a),O[i].r),1/O[i].s);for(int j=0;j<3;j++){F x=fmodf(q.x*(j==1?3.0f:4.6f)+9,1),y=j==0?(x<.1f?0:x<.14f?-.2f*(x-.1f)/.04f:x<.19f?-.2f+1.2f*(x-.14f)/.05f:x<.24f?1-1.35f*(x-.19f)/.05f:x<.29f?-.35f+.35f*(x-.24f)/.05f:x>.5f&&x<.7f?.2f*sinf((x-.5f)*15.7f):0):j==1?.45f*powf(fabsf(sinf(x*3.14f)),2):.25f*sinf(x*6.28f);F yy=.59f-.15f*j+y*.055f;F e=fabsf(q.y-yy);if(q.x<.14f)em=add(em,mul(j==0?v(.1f,3,.5f):j==1?v(.2f,1.2f,3):v(3,2,.2f),ss(.012f,.003f,e)));}
  if(q.x>.17f&&q.x<.33f)for(int j=0;j<3;j++){V e=v(q.x-.25f,q.y-(.59f-.15f*j),0);if(fabsf(e.x)<.06f&&fabsf(e.y)<.035f&&(fabsf(fabsf(e.x)-.03f)>.008f))em=add(em,j==0?v(.1f,1.8f,.4f):j==1?v(.15f,.7f,1.8f):v(1.8f,1.2f,.15f));}em=add(em,v(.01f,.03f,.05f));sp=.5f;}
 else if(h.m==DINDING){a=p.y<.95f?v(.05f,.15f,.17f):v(.10f,.24f,.26f);if(fabsf(p.y-.97f)<.03f)a=v(.35f,.42f,.42f);sp=.05f;}
 else if(h.m==KACA){a=v(.012f,.018f,.025f);rf=.40f;sp=1.8f;gl=90;}
 else if(h.m==SELIMUT){a=mul(v(.30f,.48f,.60f),.85f+.3f*f);if(fabsf(p.x-O[0].a.x+.02f)<.0f)a=v(.8f,.8f,.8f);sp=.05f;}
 else if(h.m==BELANG){F w=0;if(h.t>=20){F u=fmodf(h.t,1);w=h.t<22?ss(.80f,.84f,u):ss(.55f,.6f,u);}else if(h.t>=10){w=ss(.72f,.78f,fmodf(h.t,1));}else w=noise(mul(p,22))>.76f?.8f:0;a=mix(v(.022f,.018f,.020f),v(.78f,.76f,.72f),w);sp=.7f;gl=34;}
 else if(h.m==SAYAP){a=v(.30f,.28f,.27f);F vn=fabsf(sinf(h.t));em=mul(Q==11?v(.42f,.18f,.10f):v(.20f,.18f,.12f),.5f+.7f*ss(.9f,1,vn));sp=.9f;}
 else if(h.m==1)a=mul(v(.10f,.07f,.055f),.6f+.8f*noise(v(p.x*2,p.y*24,p.z*2)));else if(h.m==2)a=mul(v(.09f,.045f,.04f),.6f+.8f*f);else if(h.m==3)a=v(.06f,.04f,.03f);else if(h.m==4){em=mul(v(2.8f,1.3f,.35f),h.t);a=v(0,0,0);}else if(h.m==5)a=v(.01f,.012f,.016f);
 F sh=shadow(add(p,mul(n,.012f)),L,smx),A=ao(p,n),d=cl(dot(n,L),0,1)*sh,vn=cl(-dot(rd,n),0,1),fr=powf(1-vn,4);
 V s=mm(a,add(mul(K,d),add(mul(rc,cl(dot(n,R)*.7f+.3f,0,1)),mul(am,.4f+.6f*A))));V Hh=nrm(sub(L,rd));s=add(s,mul(K,sp*powf(cl(dot(n,Hh),0,1),gl)*sh*.5f));Hh=nrm(sub(R,rd));s=add(s,mul(rc,sp*powf(cl(dot(n,Hh),0,1),gl*.5f)*.4f));s=add(s,mul(TR?am:add(rc,mul(K,.25f)),fr*.45f*(.3f+.7f*A)*(rf>0?0:1)));
 if(Q==0){V q=sub(p,add(NZ,mul(ND,1.2f)));F l=dot(q,q);s=add(s,mul(mm(a,v(1.6f,.75f,.25f)),cl(-dot(n,nrm(q)),0,1)/(1+l*.6f)));}
 if(Q==9){V lp=kw(&G[0],add(G[0].h[1],mul(nrm(v(0,-.75f,.62f)),.2f))),D=ry(nrm(v(0,-.75f,.62f)),-G[0].yaw),q=sub(p,lp);F l=len(q),e=ss(.76f,.95f,dot(nrm(q),D));s=add(s,mul(mm(a,v(9,7.4f,4.6f)),e/(1+l*l*2.0f)*cl(-dot(n,nrm(q)),0,1)));V q2=sub(p,v(.55f,.55f,.75f));F l2=dot(q2,q2);s=add(s,mul(mm(a,v(.95f,.72f,.38f)),cl(-dot(n,nrm(q2)),0,1)/(.35f+l2*1.6f)));}
 if(Q==10){for(int i=0;i<2;i++){V q=sub(p,v(.3f,2.35f,i?.9f:-.9f));q=sub(p,v(.45f,2.3f,i?.75f:-.6f));F l=dot(q,q);s=add(s,mul(mm(a,i?v(9,.5f,.3f):v(.4f,1.2f,9)),cl(-dot(n,nrm(q)),0,1)/(1+l*1.1f)));}V q=sub(p,v(2.3f,.7f,.3f));F l=dot(q,q);if(q.x>-.1f)s=add(s,mul(mm(a,v(7,5,2.6f)),cl(-dot(n,nrm(q))+.1f,0,1)/(1+l)));}
 if(Q==4||Q==5){V q=sub(p,v(-.9f,2.25f,-.5f));F l=dot(q,q);s=add(s,mul(mm(a,v(2.1f,1.45f,.75f)),cl(-dot(n,nrm(q)),0,1)/(.5f+l)));}
 if(Q==6||Q==7){F l=0;int gx=roundf(p.x/SZ),gz=roundf(p.z/SZ);for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)if(jk(gx+i,gz+j)>0){V q=sub(p,v((gx+i)*SZ+(hs(gx+i,gz+j,1)-.5f)*.42f,.55f,(gz+j)*SZ+(hs(gx+i,gz+j,2)-.5f)*.42f));F e=dot(q,q);l+=cl(-dot(n,nrm(q))*.7f+.3f,0,1)/(.25f+e*2.2f);}s=add(s,mul(add(mul(a,1),v(.02f,.004f,.004f)),0));s=add(s,mm(add(a,v(.03f,.02f,.02f)),mul(v(.72f,.05f,.035f),l)));}
 s=add(s,em);s=mul(s,.42f+.58f*A);
 if(rf>0&&b<1){V r=sub(rd,mul(n,2*dot(rd,n)));F t2;V q=warna(add(p,mul(n,.02f)),r,b+1,&t2);F kk=cl(rf*(.22f+.78f*powf(1-vn,3))*1.6f,0,1);s=add(mul(s,1-kk*.6f),mul(q,kk));}
 F fg=0;V fc=langit(v(rd.x,mx(rd.y,.02f),rd.z));if(Q==0)fg=1-expf(-mx(t-4,0)*.05f);else if(Q==1){fg=1-expf(-mx(t-4,0)*.05f);}else if(Q==2||Q==3)fg=1-expf(-mx(t-7,0)*.045f);else if(Q==6||Q==7){fg=1-expf(-powf(mx(t-(Q==6?6:2.5f),0)*.11f,1.5f));}else if(Q==8)fg=1-expf(-mx(t-4.0f,0)*.07f);else if(Q==9)fg=1-expf(-mx(t-3,0)*.13f);else if(Q==10)fg=1-expf(-mx(t-6,0)*.09f);else if(Q==11)fg=1-expf(-mx(t-5,0)*.05f);
 c=mix(s,fc,cl(fg,0,1));}
 if((Q==0||Q==1)&&b==0){F T=1;V ac=v(0,0,0);F te=mn(hit?t:14,12),st=.11f;for(F x=1.2f+st*hs((int)(rd.x*9999),(int)(rd.y*9999),3);x<te&&T>.02f;x+=st*(1+x*.05f)){V p=add(ro,mul(rd,x));F d=asap(p);if(d<.004f)continue;F d2=asap(add(p,mul(MN,.28f)));F lt=expf(-d2*.75f);V cc;if(Q==0){F ph=powf(cl(dot(rd,MN),0,1),6);V q=sub(p,NZ);cc=add(mul(v(1.75f,.74f,.22f),lt*(.40f+1.4f*ph)),mul(v(.055f,.075f,.13f),1));cc=add(cc,mul(v(.7f,.3f,.09f),expf(-dot(q,q)*.6f)));}else cc=add(mul(v(1.05f,.95f,.76f),lt*.85f),v(.40f,.46f,.50f));F al=1-expf(-d*st*(Q==0?1.35f:1.5f));ac=add(ac,mul(cc,T*al));T*=1-al;}c=add(mul(c,T),ac);}
 if(Q==9&&b==0){V lp=kw(&G[0],add(G[0].h[1],mul(nrm(v(0,-.75f,.62f)),.2f))),D=ry(nrm(v(0,-.75f,.62f)),-G[0].yaw);F s=0;for(int i=0;i<40;i++){F x=1.5f+i*.12f;if(x>(hit?t:99))break;V q=sub(add(ro,mul(rd,x)),lp);F l=len(q);s+=ss(.90f,.985f,dot(nrm(q),D))/(.25f+l*l*3)*.12f;}c=add(c,mul(v(.55f,.44f,.26f),s));}
 if(Q==10&&b==0){for(int i=0;i<2;i++){Obj*o=&O[0];V l=add(o->a,ry(mul(v(i?.72f:.08f,1.95f,.25f),o->s),-o->r));V q=sub(l,ro);F e=len(sub(q,mul(rd,dot(q,rd))));if(dot(q,rd)<*tt+.4f)c=add(c,mul(i?v(1.6f,.10f,.05f):v(.08f,.25f,1.8f),.055f/(.03f+e*e*1.6f)*.42f));}}
 return c;}
int main(int c,char**g){Q=atoi(g[1]);int W=atoi(g[2]),Hh=atoi(g[3]),AA=atoi(g[4]);SC=99;V ro=v(0,1,5),ta=v(0,1,0),z=v(0,0,0);F fov=2;srand(3);TR=Q==1||Q==2||Q==3||Q==8;MN=nrm(v(-.5f,.8f,.5f));
 #define P(m,x,y,zz,yaw,s,t) put(v(x,y,zz),z,yaw,s,m,t)
 #define L_ v(-.16f,0,.12f)
 #define R_ v(.16f,0,-.10f)
 if(Q==0||Q==1){Or*o=org(v(-1.05f,0,.15f),-1.02f,1.12f,.84f,.10f,v(.27f,1.06f,.30f),v(.20f,1.0f,.62f),v(.15f,0,-.20f),v(-.12f,0,.30f),Q?HIJAU:NAVY,Q?HIJAU:NAVY,3,1);NZ=kw(o,v(.27f,.925f,1.2f));ND=ry(nrm(v(0,-.02f,1)),-o->yaw);
  Obj*r=P(RUMAH,-2.6f,0,-4.2f,.25f,1.25f,KRIM);r->b=v(MERAH,Q==0,0);r=P(RUMAH,1.6f,0,-5.2f,-.15f,1.25f,PUTIH);r->b=v(BIRU,Q==0,0);r=P(RUMAH,5.2f,0,-4.6f,-.4f,1.25f,KRIM);r->b=v(PERANG,Q==0,0);P(POKOK,-4.4f,0,-2.4f,1,1.1f,0);P(POKOK,3.9f,0,-3.2f,2,.95f,0);P(PAGAR,-3.2f,0,-1.9f,0,1,PUTIH);P(PAGAR,2.6f,0,-2.6f,0,1,PUTIH);
  MN=Q==0?nrm(v(.62f,.30f,-.9f)):nrm(v(.55f,.62f,-.75f));ro=v(.30f,1.05f,4.4f);ta=v(.22f,1.18f,0);fov=2.55f;}
 else if(Q==2||Q==3){
  org(v(-1.45f,0,.55f),-.35f,1.08f,.85f,.18f,v(.14f,1.12f,.30f),v(.02f,.82f,.44f),v(.16f,0,-.18f),v(-.14f,0,.22f),BIRU,HITAM,0,2);
  org(v(-.25f,0,-.5f),.45f,1.0f,.84f,.10f,v(.26f,.80f,.22f),v(-.22f,.92f,.28f),R_,L_,PINK,NAVY,1,3);
  org(v(1.15f,0,.35f),.95f,1.08f,.74f,.95f,v(.17f,.42f,.62f),v(-.17f,.42f,.62f),v(.18f,0,-.12f),v(-.18f,0,.18f),MERAH,NAVY,2,0);
  org(v(2.55f,0,-1.3f),.3f,1.04f,.85f,.18f,v(.14f,1.12f,.30f),v(.02f,.82f,.44f),v(.16f,0,-.15f),v(-.14f,0,.2f),KUNING,PERANG,0,2);
  org(v(-2.9f,0,-1.9f),-.9f,1.05f,.85f,.05f,v(.28f,.82f,.15f),v(-.24f,1.0f,.32f),R_,L_,HIJAU,HITAM,1,3);org(v(.75f,0,-2.6f),-.2f,1.05f,.85f,.12f,v(.14f,1.12f,.30f),v(.02f,.82f,.44f),R_,L_,JINGGA,NAVY,2,2);
  {Or*o=&G[2];V w=kw(o,v(0,.12f,.66f));P(TAYAR,w.x,.02f,w.z,0,.82f,0);}
  P(TONG,-2.55f,0,.15f,.35f,1,HIJAU);P(TONG,-3.3f,0,-.2f,.2f,1,BIRU);P(BEGSAMPAH,.30f,0,.85f,.4f,.95f,HITAM);P(BEGSAMPAH,2.15f,0,.55f,1.4f,.85f,HITAM);P(BEGSAMPAH,2.75f,0,.25f,2.4f,.95f,NAVY);P(TIN,-.62f,0,1.05f,0,.75f,MERAH);P(BOTOL,-.15f,0,1.45f,.7f,.8f,TEAL);
  Obj*r=P(RUMAH,-3.0f,0,-5.4f,.2f,1.35f,KRIM);r->b=v(MERAH,0,0);r=P(RUMAH,1.8f,0,-6.2f,-.1f,1.35f,PUTIH);r->b=v(BIRU,0,0);r=P(RUMAH,6.0f,0,-5.4f,-.4f,1.35f,KRIM);r->b=v(JINGGA,0,0);P(POKOK,4.3f,0,-3.4f,.5f,1.15f,0);P(POKOK,-5.2f,0,-3.6f,2,1.2f,0);P(PAGAR,-1.8f,0,-3.6f,0,1,PUTIH);P(PAGAR,2.3f,0,-3.7f,0,1,PUTIH);for(int i=0;i<14;i++)P(RUMPAI,-4+8*rnd(),0,-2.8f+4.6f*rnd(),rnd()*6,.6f+.5f*rnd(),0);
  MN=Q==2?nrm(v(-.55f,.75f,.55f)):nrm(v(.75f,.45f,.45f));if(Q==2){ro=v(.15f,1.75f,6.6f);ta=v(.05f,.88f,-.3f);fov=2.45f;}else{ro=v(2.9f,1.05f,3.7f);ta=v(.55f,.78f,-.1f);fov=2.1f;}}
 else if(Q==4||Q==5){Obj*o=P(KATIL,.1f,0,0,0,1,0);o=P(TIANG,-1.02f,0,.62f,.15f,1.02f,0);o->b=v(1.18f,.965f,-.42f);P(MONITOR,-1.35f,1.25f,-1.05f,-.25f,1.05f,0);if(Q==4){Or*n=org(v(.55f,0,-.95f),.35f,1.06f,.84f,.10f,v(.12f,1.05f,.36f),v(-.10f,1.02f,.38f),R_,L_,PUTIH,PUTIH,1,0);(void)n;P(TIANG,1.9f,0,-1.1f,2,1,0)->b=v(.4f,.4f,0);}MN=nrm(v(.45f,.75f,-.35f));MN=nrm(v(.55f,.85f,.55f));if(Q==4){ro=v(1.15f,1.80f,3.5f);ta=v(-.10f,1.10f,-.1f);fov=2.35f;}else{ro=v(-.25f,1.50f,2.0f);ta=v(-.50f,1.52f,.1f);fov=2.3f;}}
 else if(Q==6){ro=v(1.2f,4.9f,7.4f);ta=v(0,.35f,.4f);fov=2.15f;MN=nrm(v(-.4f,.85f,.4f));}
 else if(Q==7){ro=v(.55f,.62f,2.7f);ta=v(.05f,.74f,0);fov=1.95f;MN=nrm(v(-.4f,.75f,.6f));}
 else if(Q==8){P(TAYAR,-.55f,0,.25f,.2f,1.35f,0);P(PASU,.72f,0,.0f,0,1.05f,JINGGA);P(BALDI,-1.55f,0,-.75f,.7f,1.05f,BIRU);P(TIN,.42f,0,.95f,0,.9f,MERAH);P(BOTOL,1.35f,.0f,.80f,-.45f,1,TEAL);P(TIN,1.75f,0,-.35f,0,.95f,KUNING);P(BOTOL,-1.35f,0,1.0f,.5f,.9f,HIJAU);P(TAYAR,1.0f,0,-1.6f,.2f,1.35f,0);P(TAYAR,1.05f,.35f,-1.62f,1.2f,1.3f,0);for(int i=0;i<16;i++)P(RUMPAI,-3+6*rnd(),0,-2.8f+2.6f*rnd(),rnd()*6,.8f+.7f*rnd(),0);P(NYAMUK,.05f,1.12f,.45f,.5f,.34f,.10f);P(NYAMUK,-1.25f,1.30f,-.2f,-.5f,.22f,-.1f);P(NYAMUK,1.35f,1.18f,-.1f,2.6f,.20f,.1f);
  MN=nrm(v(.55f,.42f,-.65f));ro=v(.15f,1.65f,3.7f);ta=v(.0f,.45f,-.1f);fov=2.05f;}
 else if(Q==9){org(v(-.62f,0,.05f),-1.05f,1.18f,.44f,.62f,v(.10f,.86f,.50f),v(-.12f,.50f,.62f),v(.17f,0,-.25f),v(-.17f,0,.28f),NAVY,HITAM,2,4)->kp=2;P(BALDI,.45f,0,.42f,.4f,1.0f,MERAH);P(TAYAR,1.55f,0,-.35f,0,1.15f,0);P(PASU,-1.75f,0,-.55f,0,1,JINGGA);P(TIN,1.25f,0,.75f,0,.9f,HIJAU);Obj*r=P(RUMAH,2.2f,0,-4.6f,-.2f,1.25f,KRIM);r->b=v(PERANG,1,0);r=P(RUMAH,-2.6f,0,-5.2f,.2f,1.25f,PUTIH);r->b=v(NAVY,1,0);P(POKOK,-3.6f,0,-2.6f,0,1.05f,0);P(PAGAR,.6f,0,-2.5f,0,1,PUTIH);for(int i=0;i<10;i++)P(RUMPAI,-3+6*rnd(),0,-2.4f+2.2f*rnd(),rnd()*6,.8f+.5f*rnd(),0);MN=nrm(v(.5f,.7f,-.5f));ro=v(.55f,1.10f,3.6f);ta=v(.02f,.60f,0);fov=2.05f;}
 else if(Q==10){P(VAN,-.25f,0,0,-.62f,1.1f,0);MN=nrm(v(-.3f,.9f,.5f));ro=v(1.35f,.95f,5.8f);ta=v(.0f,1.08f,0);fov=2.25f;}
 else if(Q==11){put(v(-1.9f,-.5f,-3.4f),z,.35f,1,KAMPUNG,1);put(v(2.1f,-.5f,-4.6f),z,-.3f,1,KAMPUNG,.9f);put(v(5.2f,-.5f,-6.5f),z,-.5f,1,KAMPUNG,.6f);put(v(-5.0f,-.5f,-6.0f),z,.5f,1,KAMPUNG,.7f);P(POKOK,-4.4f,-.5f,-4.2f,0,1.2f,0);P(POKOK,4.3f,-.5f,-3.7f,1,1.05f,0);
  F M[][6]={{.45f,1.62f,1.35f,.35f,.62f,.12f},{-1.35f,2.15f,.2f,-.35f,.42f,-.1f},{1.75f,2.45f,-.6f,.6f,.42f,.2f},{-.35f,2.75f,-1.4f,.2f,.36f,0},{-2.5f,1.6f,-.4f,.9f,.34f,.2f},{2.7f,1.35f,-.2f,2.7f,.32f,-.15f},{.9f,3.2f,-2.2f,-.6f,.34f,.1f},{-1.9f,3.2f,-2.4f,.5f,.32f,0},{3.1f,3.0f,-2.4f,.1f,.32f,.2f},{-3.4f,2.6f,-2.0f,2.9f,.32f,.1f}};for(int i=0;i<10;i++)P(NYAMUK,M[i][0],M[i][1],M[i][2],M[i][3],M[i][4],M[i][5])->b=v(sinf(i*2.f),0,0);
  MN=nrm(v(.10f,.36f,-1));ro=v(.1f,.75f,4.6f);ta=v(.05f,1.35f,-1);fov=1.85f;}
 V f=nrm(sub(ta,ro)),r=nrm(cross(f,v(0,1,0))),u=cross(r,f);unsigned char*o=malloc(W*Hh*3);V*B1=malloc(sizeof(V)*W*Hh);F ex=TR?1.0f:1.25f;
 #define SAMP(XX,YY,Z) {F a=(2*(XX)-W)/(W*.62f),b=-(2*(YY)-Hh)/(W*.62f);V rd=nrm(add(mul(f,fov),add(mul(r,a),mul(u,b))));F t;V q=mul(warna(ro,rd,0,&t),ex);Z=v(cl(q.x*(2.51f*q.x+.03f)/(q.x*(2.43f*q.x+.59f)+.14f),0,1),cl(q.y*(2.51f*q.y+.03f)/(q.y*(2.43f*q.y+.59f)+.14f),0,1),cl(q.z*(2.51f*q.z+.03f)/(q.z*(2.43f*q.z+.59f)+.14f),0,1));}
 #pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<Hh;y++)for(int x=0;x<W;x++)SAMP(x+.3f,y+.3f,B1[y*W+x]);
 #pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<Hh;y++)for(int x=0;x<W;x++){V s=B1[y*W+x];F kn=0;for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){int X=x+i,Y=y+j;if(X<0||Y<0||X>=W||Y>=Hh)continue;V e=B1[Y*W+X];kn=mx(kn,mx(fabsf(sqrtf(e.x)-sqrtf(s.x)),mx(fabsf(sqrtf(e.y)-sqrtf(s.y)),fabsf(sqrtf(e.z)-sqrtf(s.z)))));}
  if(AA>1&&kn>.07f){V zz;SAMP(x+.8f,y+.3f,zz);s=add(s,zz);SAMP(x+.3f,y+.8f,zz);s=add(s,zz);SAMP(x+.8f,y+.8f,zz);s=add(s,zz);s=mul(s,.25f);}
  unsigned char*B=o+3*(y*W+x);F gn=(hs(x,y,9)-.5f)*.014f;B[0]=255*cl(powf(mx(s.x,0),.4545f)+gn,0,1);B[1]=255*cl(powf(mx(s.y,0),.4545f)+gn,0,1);B[2]=255*cl(powf(mx(s.z,0),.4545f)+gn,0,1);}
 printf("P6\n%d %d\n255\n",W,Hh);fwrite(o,1,W*Hh*3,stdout);return 0;}
