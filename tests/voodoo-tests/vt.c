/* vt.c: a landscape on a Voodoo Graphics card, on the bare PC. Our own code. */
typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
static inline void outl(u16 p,u32 v){asm volatile("outl %0,%1"::"a"(v),"Nd"(p));}
static inline u32 inl(u16 p){u32 v;asm volatile("inl %1,%0":"=a"(v):"Nd"(p));return v;}
static inline void outb(u16 p,u8 v){asm volatile("outb %0,%1"::"a"(v),"Nd"(p));}
static inline u8 inb(u16 p){u8 v;asm volatile("inb %1,%0":"=a"(v):"Nd"(p));return v;}
asm(".section .start,\"ax\"\n call cmain\n1: hlt\n jmp 1b\n.text");
static volatile u32 *R; static volatile float *F;
#define W(o,v) (R[(o)/4]=(v))
#define FW(o,v) (F[(o)/4]=(v))
static u32 cfg(int d,int r){outl(0xcf8,0x80000000|d<<11|r);return inl(0xcfc);}
static void cfgw(int d,int r,u32 v){outl(0xcf8,0x80000000|d<<11|r);outl(0xcfc,v);}
static float sinf_(float x){float r;asm("fsin":"=t"(r):"0"(x));return r;}
static float cosf_(float x){float r;asm("fcos":"=t"(r):"0"(x));return r;}
static int sec(void){int a,b;do{outb(0x70,0);a=inb(0x71);outb(0x70,0);b=inb(0x71);}while(a!=b);return (a>>4)*10+(a&15);}
static int row; static void put(const char*s,int n,int show){u16*v=(u16*)0xb8000+row*80;while(*s)*v++=0x1f00|*s++;if(show){char b[12];int i=0;do{b[i++]='0'+n%10;n/=10;}while(n);while(i)*v++=0x1f00|b[--i];}row++;}
#define N 32
typedef struct{float x,y,z,w,s,t,r,g,b;}Vx;
static Vx V[N+1][N+1]; static float H[N+1][N+1];
static int tris;
static void tri(const Vx*a,const Vx*b,const Vx*c){
  float ax=b->x-a->x,ay=b->y-a->y,bx=c->x-a->x,by=c->y-a->y,d=ax*by-bx*ay,i;
  if(d<=0)return; i=1/d;
  if(a->w<0||b->w<0||c->w<0)return;
  FW(0x88,a->x);FW(0x8c,a->y);FW(0x90,b->x);FW(0x94,b->y);FW(0x98,c->x);FW(0x9c,c->y);
#define P(m,o){float p=b->m-a->m,q=c->m-a->m;FW(0xa0+o,a->m);FW(0xc0+o,(p*by-q*ay)*i);FW(0xe0+o,(q*ax-p*bx)*i);}
  P(r,0)P(g,4)P(b,8)P(z,12)P(s,20)P(t,24)P(w,28)
  FW(0x100,d);tris++;
}
void cmain(void){
  int d,i,j,x,y,f,s0,st,n; u32 bar=0; float ang=0;
  for(d=0;d<32;d++) if(cfg(d,0)==0x0001121a) break;
  if(d==32){put("no Voodoo card",0,0);return;}
  bar=cfg(d,0x10)&~15u; if(!bar){bar=0xe0000000;cfgw(d,0x10,bar);} cfgw(d,4,2); cfgw(d,0x40,1);
  R=(u32*)bar;F=(float*)bar;
  W(0x214,10<<4|1|1<<8);W(0x218,150<<11);W(0x21c,479u<<22);W(0x210,1);
  W(0x208,0);W(0x20c,479<<16|639);W(0x220,0x2ff0060);W(0x224,0x1f00010);
  cfgw(d,0xc0,0);
  /* a 128x128 5-6-5 texture, and its smaller levels */
  W(0x300,10<<8);W(0x304,1<<2|7<<8|0<<12);W(0x30c,0);
  W(0x304,(1<<2)|(7<<8));
  for(i=1;i<=7;i++){int S=256>>i;for(y=0;y<S;y++)for(x=0;x<S;x+=2){u32 p[2];for(j=0;j<2;j++){int X=(x+j)<<i,Y=y<<i;int g=((X*37^Y*91)>>3&15)+((X>>4^Y>>4)&1?30:20);p[j]=(g*3/5)<<11|g<<5|g/4;}
    ((volatile u32*)(bar+0x800000))[(i<<15)|(y<<7)|(x>>1)]=p[0]|(S>1?p[1]:p[0])<<16;}}
  for(i=0;i<=N;i++)for(j=0;j<=N;j++)H[i][j]=sinf_(i*.5f)*cosf_(j*.4f)*1.2f+sinf_(i*.21f+j*.33f)*1.5f;
  W(0x118,640);W(0x11c,480);W(0x10c,0);W(0x108,0);
  W(0x104,1u<<27|1<<26|1|1<<2|1<<10|1<<13);      /* texture x colour */
  W(0x300,10<<8|1|6|1<<12|1<<18|1<<21|1<<27);
  s0=sec();while(sec()==s0);s0=sec();f=0;
  for(n=0;;f++){
    float c=cosf_(ang),s=sinf_(ang);ang+=.02f;
    st=sec();if(st!=s0){s0=st;if(++n==10)break;}
    W(0x148,0x6090d0);W(0x130,0xffff);W(0x110,1|1<<9|1<<10|1<<14);W(0x124,0);
    W(0x110,1|1<<3|1<<4|1<<5|1<<9|1<<10|1<<14);
    for(i=0;i<=N;i++)for(j=0;j<=N;j++){Vx*v=&V[i][j];float X=i-N/2,Z=j-N/2,h=H[i][j],xx=X*c-Z*s,zz=X*s+Z*c+20,yy=h-6,ww=zz<1?-1:1/zz,l=140+h*40;
      v->w=ww;v->x=320+xx*ww*420;v->y=200-yy*ww*420;v->z=65535*(1-ww);v->s=i*32*ww;v->t=j*32*ww;v->r=l;v->g=l;v->b=l*.8f;}
    for(i=0;i<N;i++)for(j=0;j<N;j++){tri(&V[i][j],&V[i][j+1],&V[i+1][j]);tri(&V[i+1][j],&V[i][j+1],&V[i+1][j+1]);}
    W(0x128,1);
    while((R[0]>>28&7)>2);
  }
  W(0x210,0);cfgw(d,0xe0,0);
  put("Frames in 10 s: ",f,1);put("Triangles a frame: ",tris/f,1);
}
