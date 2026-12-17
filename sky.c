// volumetric cloud sea, sky, ground and city lights. usage: sky cams.txt W H outprefix
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <omp.h>
typedef struct{float x,y,z;}V;
static V v(float x,float y,float z){V r={x,y,z};return r;}static V add(V a,V b){return v(a.x+b.x,a.y+b.y,a.z+b.z);}static V mul(V a,float s){return v(a.x*s,a.y*s,a.z*s);}static V mix(V a,V b,float t){return add(mul(a,1-t),mul(b,t));}
static float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}static V norm(V a){return mul(a,1/sqrtf(dot(a,a)));}static V cross(V a,V b){return v(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
static float cl(float x){return x<0?0:x>1?1:x;}static float ss(float a,float b,float x){x=cl((x-a)/(b-a));return x*x*(3-2*x);}
static unsigned hs(int x,int y,int z){unsigned h=x*374761393u+y*668265263u+z*2147483647u;h=(h^(h>>13))*1274126177u;return h^(h>>16);}
static float h1(int x,int y,int z){return (hs(x,y,z)&0xffffff)/16777215.f;}
#define N 128
static float*B,*D;
static float vn(float x,float y,float z,int p){int i=floorf(x),j=floorf(y),k=floorf(z);float a=x-i,b=y-j,c=z-k;a=a*a*(3-2*a);b=b*b*(3-2*b);c=c*c*(3-2*c);float r=0;for(int q=0;q<8;q++){int I=((i+(q&1))%p+p)%p,J=((j+((q>>1)&1))%p+p)%p,K=((k+(q>>2))%p+p)%p;r+=h1(I,J,K+p*31)*((q&1)?a:1-a)*(((q>>1)&1)?b:1-b)*((q>>2)?c:1-c);}return r;}
static float wor(float x,float y,float z,int p){int i=floorf(x),j=floorf(y),k=floorf(z);float m=9;for(int a=-1;a<2;a++)for(int b=-1;b<2;b++)for(int c=-1;c<2;c++){int I=((i+a)%p+p)%p,J=((j+b)%p+p)%p,K=((k+c)%p+p)%p;float dx=i+a+h1(I,J,K)-x,dy=j+b+h1(I,J,K+999)-y,dz=k+c+h1(I,J,K+1999)-z;float d=dx*dx+dy*dy+dz*dz;if(d<m)m=d;}return 1-cl(sqrtf(m));}
static void bake(){B=malloc(N*N*N*4);D=malloc(N*N*N*4);
#pragma omp parallel for
 for(int k=0;k<N;k++)for(int j=0;j<N;j++)for(int i=0;i<N;i++){float x=i/(float)N,y=j/(float)N,z=k/(float)N;
  float f=.5f*vn(x*4,y*4,z*4,4)+.27f*vn(x*8,y*8,z*8,8)+.15f*vn(x*16,y*16,z*16,16)+.08f*vn(x*32,y*32,z*32,32);float w=.6f*wor(x*4,y*4,z*4,4)+.28f*wor(x*8,y*8,z*8,8)+.12f*wor(x*16,y*16,z*16,16);B[(k*N+j)*N+i]=.42f*f+.58f*w;
  D[(k*N+j)*N+i]=.55f*wor(x*6,y*6,z*6,6)+.3f*wor(x*13,y*13,z*13,13)+.15f*wor(x*26,y*26,z*26,26);}}
static float tex(const float*A,float x,float y,float z){x*=N;y*=N;z*=N;int i=floorf(x),j=floorf(y),k=floorf(z);float a=x-i,b=y-j,c=z-k;int i1=(i+1)&(N-1),j1=(j+1)&(N-1),k1=(k+1)&(N-1);i&=N-1;j&=N-1;k&=N-1;
#define Q(K,J,I) A[((K)*N+(J))*N+(I)]
 float p=Q(k,j,i)*(1-a)+Q(k,j,i1)*a,q=Q(k,j1,i)*(1-a)+Q(k,j1,i1)*a,r=Q(k1,j,i)*(1-a)+Q(k1,j,i1)*a,s=Q(k1,j1,i)*(1-a)+Q(k1,j1,i1)*a;p=p*(1-b)+q*b;r=r*(1-b)+s*b;return p*(1-c)+r*c;}
#define CB 1350.f
#define CT 2420.f
static float den(V p,int det){float h=(p.y-CB)/(CT-CB);if(h<=0||h>=1)return 0;float big=tex(B,p.x/15000+.31f,.4f,p.z/15000+.1f);float top=.38f+1.15f*cl((big-.36f)*2.2f);float pr=ss(0,.16f,h)*(1-ss(top*.55f,top,h));if(pr<=0)return 0;
 float b=tex(B,p.x/3600,p.y/3000,p.z/3600);float d=b-(1-pr)*.62f-.30f;if(d<=0)return 0;if(det){d-=.17f*tex(D,p.x/760,p.y/760,p.z/760)*(1-cl(d*1.7f));if(d<=0)return 0;}return cl(d*3.2f);}
typedef struct{float k;V zen,hor,sun,amb;}K;
#define L(r,g,b) {powf(r/255.f,2.2f),powf(g/255.f,2.2f),powf(b/255.f,2.2f)}
static K key(float t){K a[4]={{0,L(24,92,190),L(214,226,236),L(255,224,178),L(116,152,206)},{.45f,L(44,66,140),L(255,150,92),L(255,142,82),L(122,122,176)},{.75f,L(22,28,76),L(206,92,104),L(226,84,82),L(70,66,120)},{1,L(6,9,28),L(30,36,78),L(24,26,52),L(19,23,48)}};int i=0;while(i<2&&t>a[i+1].k)i++;float u=cl((t-a[i].k)/(a[i+1].k-a[i].k));K r;r.zen=mix(a[i].zen,a[i+1].zen,u);r.hor=mix(a[i].hor,a[i+1].hor,u);r.sun=mix(a[i].sun,a[i+1].sun,u);r.amb=mix(a[i].amb,a[i+1].amb,u);return r;}
static V sky(V d,V s,K c,float tod){float y=d.y<0?0:d.y;float m=dot(d,s);float gl=powf(cl(m*.5f+.5f),3);V h=mix(mul(c.hor,.62f),c.hor,gl);h=mix(h,mix(h,c.sun,.75f),gl*gl*(1-tod*.6f));V r=mix(h,c.zen,1-expf(-y*(5.4f-2.2f*gl)));float di=ss(.99955f,.9998f,m)*(1-tod);r=add(r,mul(c.sun,di*14+powf(cl(m),900)*2.5f*(1-tod*.7f)+powf(cl(m),60)*.55f+powf(cl(m),9)*.22f));return r;}
static float ft(float x){x*=.92f;return cl((x*(2.51f*x+.03f))/(x*(2.43f*x+.59f)+.14f));}
typedef struct{float x,y,z,r,g,b,s;}P;static P*pt;static int np;
static void lt(float x,float y,float z,float r,float g,float b,float s){P p={x,y,z,r,g,b,s};pt[np++]=p;}
static float SE,RZ;
static void city(){pt=malloc(sizeof(P)*400000);np=0;srand(7);
 for(int i=0;i<240000;i++){float x=(rand()/(float)RAND_MAX-.5f)*30000,z=RZ+9000-(rand()/(float)RAND_MAX)*34000;float coast=-2600+900*sinf(z/2600)+500*sinf(z/900);if(x<coast)continue;if(fabsf(x)<520&&z<RZ+1500&&z>RZ-4300)continue;float dn=vn(x/1700+50,3,z/1700+50,512);if(rand()/(float)RAND_MAX>dn*dn*2.4f)continue;int st=rand()%10;if(st<9){if(rand()&1)x=roundf(x/190)*190+(rand()%9);else z=roundf(z/230)*230+(rand()%9);}float w=rand()/(float)RAND_MAX;if(w<.62f)lt(x,4,z,1,.62f,.25f,1.0f);else if(w<.93f)lt(x,10+rand()%40,z,1,.86f,.62f,.8f);else lt(x,30,z,.6f,.8f,1,1.1f);}
 for(int s=-1;s<2;s+=2)for(float q=0;q<3200;q+=60)lt(s*30,.5f,RZ-q,1,.93f,.78f,.62f);
 for(float q=0;q<3200;q+=30)lt(0,.3f,RZ-q,1,.97f,.9f,.22f);
 for(int i=-14;i<=14;i++)lt(i*2.1f,.4f,RZ+3,.15f,1,.45f,.4f);
 for(float q=30;q<900;q+=30)for(int i=-2;i<=2;i++)lt(i*1.6f,1.2f,RZ+q,1,.97f,.92f,.4f);for(int i=-9;i<=9;i++)lt(i*2.6f,1.2f,RZ+300,1,.97f,.92f,.4f);
 for(int i=0;i<4;i++)lt(-52-i*9,1,RZ-320,1,i<2?.95f:.1f,i<2?.9f:.08f,1);
 for(int s=-1;s<2;s+=2)for(float q=0;q<3200;q+=45)lt(s*150,.5f,RZ-q,.15f,.35f,1,.4f);}
int main(int c,char**a){int W=atoi(a[2]),H=atoi(a[3]);int w=W/2,h=H/2;bake();FILE*f=fopen(a[1],"r");float*lo=malloc(w*h*16),*im=malloc(W*H*12);unsigned char*o=malloc(W*H*3);char nm[200];fscanf(f,"%f",&SE);RZ=-(SE-1500);city();
 int id;float cx,cy,cz,tx,ty,tz,fov,alt,S,tod;while(fscanf(f,"%d %f %f %f %f %f %f %f %f %f %f",&id,&cx,&cy,&cz,&tx,&ty,&tz,&fov,&alt,&S,&tod)==11){
  V e=v(cx,cy+alt,cz-S),F=norm(v(tx-cx,ty-cy,tz-cz)),R=norm(cross(F,v(0,1,0))),U=cross(R,F);float tf=tanf(fov*.5f*M_PI/180),as=W/(float)H;K k=key(tod);float el=.235f-tod*.33f;V s=norm(v(-1,el,-.42f));V sl=norm(v(-1,el<.07f?.07f:el,-.42f));
  V P0=v(0,alt-4,-S);
#pragma omp parallel for schedule(dynamic,4)
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){V d=norm(add(F,add(mul(R,((x+.5f)/w*2-1)*tf*as),mul(U,(1-(y+.5f)/h*2)*tf))));V col=sky(d,s,k,tod);float T=1;V C=v(0,0,0);
   float tg=d.y<-1e-4f?e.y/-d.y:1e9f;V gr=col;if(d.y<0){V p=add(e,mul(d,tg));float coast=-2600+900*sinf(p.z/2600)+500*sinf(p.z/900);V land=mul(k.amb,.10f+.07f*vn(p.x/400+900,1,p.z/400+900,4096)),sea=add(mul(k.hor,.07f),mul(k.zen,.45f));V g=mix(sea,land,ss(-60,60,p.x-coast));
     if(tg<9000&&p.z<RZ&&p.z>RZ-3300&&fabsf(p.x)<33){float m=.75f+.25f*vn(p.x*2+900,2,p.z*.4f+9000,65536);g=mul(v(.011f,.013f,.02f),m);float zz=fmodf(RZ-p.z,50);float aa=tg*.0012f+.1f;float ln=(1-ss(.45f,.45f+aa,fabsf(p.x)))*(zz<30);float ed=1-ss(.5f,.5f+aa,fabsf(fabsf(p.x)-28));float th=(RZ-p.z>8&&RZ-p.z<38&&fabsf(p.x)<27&&fabsf(p.x)>2&&fmodf(fabsf(p.x),3.6f)<1.9f);g=add(g,mul(v(.10f,.10f,.11f),cl(ln+ed*.6f+th)));
       float dz=P0.z-p.z;float pool=expf(-powf((dz-55)/48,2)-powf(p.x/(6+dz*.1f),2))*cl(1-(alt-5)/90);if(dz>0)g=add(g,mul(v(.5f,.47f,.4f),pool*(.16f+.9f*cl(ln+ed+th))));}
     float fg=1-expf(-tg/(15000));V hz=sky(norm(v(d.x,.004f,d.z)),s,k,tod);gr=mix(g,hz,fg);col=gr;}
   float t0,t1;if(fabsf(d.y)<1e-5f)d.y=1e-5f;float a0=(CB-e.y)/d.y,a1=(CT-e.y)/d.y;if(a0>a1){float q=a0;a0=a1;a1=q;}t0=a0<0?0:a0;t1=a1;if(t1>46000)t1=46000;
   if(t1>t0){float g=.85f*0+.55f,m=dot(d,sl);float ph=.30f+.95f*(1-g*g)/powf(1+g*g-2*g*m,1.5f)*.42f;float t=t0+h1(x,y,17)*(18+t0*.012f);int n=0;while(t<t1&&T>.015f&&n++<150){float dt=20+t*.014f;V p=add(e,mul(d,t));float q=den(p,t<14000);if(q>0){float od=0;float ls=55;for(int i=0;i<5;i++){V lp=add(p,mul(sl,ls*(i+.5f)));od+=den(lp,i<2&&t<6000)*ls;ls*=1.55f;}
       float be=expf(-od*.0085f)*.8f+.2f*expf(-od*.0016f);float hh=(p.y-CB)/(CT-CB);V li=add(mul(k.sun,be*ph*1.75f),mul(k.amb,.35f+.75f*hh));float cg=tod*tod*expf(-hh*3.2f)*.05f;li=add(li,v(cg,cg*.55f,cg*.22f));float ex=expf(-q*dt*.011f);float fg=1-expf(-t/26000);V hz=sky(norm(v(d.x,.015f,d.z)),s,k,tod);li=mix(li,hz,fg);C=add(C,mul(li,T*(1-ex)));T*=ex;}t+=q>0?dt:dt*1.5f;}}
   C=add(C,mul(col,T));float*q=lo+(y*w+x)*4;q[0]=C.x;q[1]=C.y;q[2]=C.z;q[3]=T;}
#pragma omp parallel for
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){float u=(x+.5f)/2-.5f,q=(y+.5f)/2-.5f;int i=u<0?0:(int)u,j=q<0?0:(int)q;if(i>w-2)i=w-2;if(j>h-2)j=h-2;float A=cl(u-i),Bb=cl(q-j);for(int n=0;n<3;n++){float*p=lo+(j*w+i)*4+n;im[(y*W+x)*3+n]=(p[0]*(1-A)+p[4]*A)*(1-Bb)+(p[w*4]*(1-A)+p[w*4+4]*A)*Bb;}}
  float on=ss(.45f,.95f,tod);if(on>0&&alt<2900){float fc=H*.5f/tf;for(int i=0;i<np;i++){V r=v(pt[i].x-e.x,pt[i].y-e.y,pt[i].z-e.z);float zc=dot(r,F);if(zc<3)continue;float sx=W*.5f+dot(r,R)/zc*fc,sy=H*.5f-dot(r,U)/zc*fc;if(sx<-20||sy<-20||sx>W+20||sy>H+20)continue;int lx=sx/2,ly=sy/2;lx=lx<0?0:lx>=w?w-1:lx;ly=ly<0?0:ly>=h?h-1:ly;float T=lo[(ly*w+lx)*4+3];if(T<.02f)continue;float pr=pt[i].s*fc/zc;float rd=pr*.8f;if(rd<.75f)rd=.75f;if(rd>9)rd=9;float br=on*T*expf(-zc/13000)*(pr>.5f?2.2f:.35f+pr*3.6f);int q=rd*3.5f+1;for(int yy=(int)sy-q;yy<=(int)sy+q;yy++)for(int xx=(int)sx-q;xx<=(int)sx+q;xx++){if(xx<0||yy<0||xx>=W||yy>=H)continue;float d2=((xx+.5f-sx)*(xx+.5f-sx)+(yy+.5f-sy)*(yy+.5f-sy))/(rd*rd);float g=br*(expf(-d2*2.2f)+.10f*expf(-d2*.35f));float*p=im+(yy*W+xx)*3;p[0]+=pt[i].r*g;p[1]+=pt[i].g*g;p[2]+=pt[i].b*g;}}}
#pragma omp parallel for
  for(int i=0;i<W*H;i++){float n=(h1(i,id,5)-.5f)/255*1.6f;for(int q=0;q<3;q++)o[i*3+q]=cl(powf(ft(im[i*3+q]),1/2.2f)+n)*255;}
  snprintf(nm,200,"%s%03d.ppm",a[4],id);FILE*g=fopen(nm,"wb");fprintf(g,"P6\n%d %d\n255\n",W,H);fwrite(o,1,W*H*3,g);fclose(g);}
 return 0;}
