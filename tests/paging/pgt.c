/* pgt.c: a bare PC program that keeps changing its page tables, flushes them in every way there is, and checks that reads, writes, calls and
   instructions across two pages see the new ones. Multiboot; answers on the serial port. gcc -m32; SEED and ROUNDS by -D */
typedef unsigned u32; typedef unsigned char u8;
__attribute__((section(".mb"),used)) const u32 mb[3]={0x1BADB002,0,-0x1BADB002};
#define N 96            /* pages played with */
#define V 0x40000000u   /* their addresses */
#define P 0x01000000u   /* and where they are */
static u32 pd[2][1024] __attribute__((aligned(4096))), low[1024] __attribute__((aligned(4096))), low2[1024] __attribute__((aligned(4096))), pt[2][1024] __attribute__((aligned(4096)));
static u32 idt[512] __attribute__((aligned(8))); volatile u32 faults,ferr; static u32 r=SEED;
static u32 rnd(void){ r=r*1664525u+1013904223u; return (r>>8)^(r<<5&0xff000000); }
static void out(u8 c){ asm volatile("outb %0,%%dx"::"a"(c),"d"(0x3f8)); }
static void s(const char*p){ while(*p)out(*p++); } static void h(u32 x){ for(int i=28;i>=0;i-=4)out("0123456789abcdef"[x>>i&15]); out(' '); }
static void quit(int v){ asm volatile("outb %%al,%%dx"::"a"(v),"d"(0xf4)); for(;;); }
static void bad(const char*w,u32 a,u32 b,u32 c){ s("WRONG "); s(w); h(a); h(b); h(c); out('\n'); quit(1); }
extern void pf(void); asm(".globl pf\npf: push %eax; mov 4(%esp),%eax; mov %eax,ferr; incl faults; mov %cr2,%eax; pop %eax; add $4,%esp; movl $resume,(%esp); iret");
static void cr3(u32 x){ asm volatile("mov %0,%%cr3"::"r"(x):"memory"); }
/* each returns 1 if it faulted */
static int rd(u32 a,u32*v){ u32 f=faults,x=0; asm volatile("movl (%1),%0\n":"=r"(x):"r"(a):"memory"); *v=x; return faults!=f; }
extern u32 acc(u32 op,u32 a,u32 v); asm("acc: push %ebx; push %esi; push %edi; push %ebp; mov %esp,savesp; mov 20(%esp),%eax; mov 24(%esp),%ecx; mov 28(%esp),%edx; cmp $1,%eax; je 1f; cmp $2,%eax; je 2f; mov (%ecx),%eax; jmp 3f\n1: mov %edx,(%ecx); mov %edx,%eax; jmp 3f\n2: xor %eax,%eax; call *%ecx\n3: pop %ebp; pop %edi; pop %esi; pop %ebx; ret\n.globl resume\nresume: mov savesp,%esp; mov $0xdeadbeef,%eax; pop %ebp; pop %edi; pop %esi; pop %ebx; ret"); u32 savesp;
static u32 val[N];  /* what physical page i holds at its word 0x100 */
static void fill(int i){ u32*p=(u32*)(P+i*4096); u8*b=(u8*)p; val[i]=0x5000+i; p[64]=val[i]; b[0]=i; b[1]=0x77; b[2]=0xc3; /* end of an instruction */
 b[0x10]=0xb8; *(u32*)(b+0x11)=0x9000+i; b[0x15]=0xc3; b[0xffd]=0xb8; b[0xffe]=i; b[0xfff]=0x55; }
void go(void){ u32 cur=0,tot=0,nf=0;
 for(int i=0;i<1024;i++){ low[i]=i<<12|3; low2[i]=(i+1024)<<12|3; }
 u32 low3p=0; for(int d=0;d<2;d++){ pd[d][0]=(u32)low|3; pd[d][1]=(u32)low2|3; pd[d][P>>22]=P|0x83; pd[d][V>>22]=(u32)pt[d]|3; } (void)low3p;
 /* no 4 MB pages: a table for P too */
 static u32 pp[1024] __attribute__((aligned(4096))); for(int i=0;i<1024;i++)pp[i]=(P+i*4096)|3; pd[0][P>>22]=pd[1][P>>22]=(u32)pp|3;
 for(int i=0;i<N;i++)fill(i);
 for(int d=0;d<2;d++)for(int i=0;i<N;i++)pt[d][i]=(P+(i*7+d*31)%N*4096)|3;
 idt[14*2]=((u32)pf&0xffff)|0x00080000; { u32 cs; asm("mov %%cs,%0":"=r"(cs)); idt[14*2]=((u32)pf&0xffff)|cs<<16; } idt[14*2+1]=((u32)pf&0xffff0000)|0x8e00; struct{unsigned short l;u32 b;}__attribute__((packed)) ip={4095,(u32)idt}; asm volatile("lidt %0"::"m"(ip));
 cr3((u32)pd[0]); { u32 c; asm volatile("mov %%cr0,%0":"=r"(c)); c|=0x80010000; asm volatile("mov %0,%%cr0; jmp 1f; 1:"::"r"(c)); }
 for(u32 n=0;n<ROUNDS;n++){
  int k=rnd()%7; u32 ch[8]; int nc=0,multi=0;
  for(int i=0;i<k;i++){ int d=rnd()%4?cur:cur^1; u32 pg=rnd()%N; u32*e=&pt[d][pg]; switch(rnd()%7){ case 0: case 1: *e=(P+rnd()%N*4096)|3; break; case 2: *e&=~1; break; case 3: *e=(P+rnd()%N*4096)|1; break; case 4: *e&=~0x20; break; case 5: *e&=~0x40; break; case 6: { u32 q=rnd()%N,t=*e; *e=pt[d][q]; pt[d][q]=t; if(d==cur)multi=1; } } if(d==cur)ch[nc++]=pg; }
  switch(rnd()%6){ case 0: cur^=1; cr3((u32)pd[cur]); break; case 1: if(!multi){ for(int i=0;i<nc;i++)asm volatile("invlpg (%0)"::"r"(V+ch[i]*4096):"memory"); break; } /* fall through */
   case 2: if(rnd()%16==0){ static u32 alt[2][1024] __attribute__((aligned(4096))); for(int i=0;i<1024;i++)alt[cur][i]=pt[cur][i]; /* another table with the same words, then a different word in it */ pd[cur][V>>22]=(u32)alt[cur]|3; cr3((u32)pd[cur]); u32 pg=rnd()%(N-1); alt[cur][pg]=(P+rnd()%N*4096)|3; cr3((u32)pd[cur]); if(acc(0,V+pg*4096+0x100,0)!=val[(alt[cur][pg]-P)>>12])bad("table",pg,0,0); for(int i=0;i<1024;i++)pt[cur][i]=alt[cur][i]; pd[cur][V>>22]=(u32)pt[cur]|3; }
   default: cr3((u32)pd[cur]); }
  int m=rnd()%40; for(int i=0;i<m;i++){ u32 pg=rnd()%(N-1),e=pt[cur][pg],a=V+pg*4096,ph=((e&~0xfff)-P)>>12,op=rnd()%4,f=faults,x; tot++;
   if(op==0){ x=acc(0,a+0x100,0); if(e&1){ if(faults!=f||x!=val[ph])bad("read",a,x,val[ph]); if(!(pt[cur][pg]&0x20))bad("A read",a,e,pt[cur][pg]); } else if(faults==f)bad("no fault",a,e,x); }
   else if(op==1){ x=acc(1,a+0x100,val[ph]); int ok=(e&3)==3; if(ok){ if(faults!=f)bad("write",a,e,ferr); if((pt[cur][pg]&0x60)!=0x60)bad("D",a,e,pt[cur][pg]); } else if(faults==f)bad("write no fault",a,e,x); }
   else if(op==2){ x=acc(2,a+0x10,0); if(e&1){ if(faults!=f||x!=0x9000+ph)bad("call",a,x,0x9000+ph); if(!(pt[cur][pg]&0x20))bad("A call",a,e,pt[cur][pg]); } else if(faults==f)bad("call no fault",a,e,x); }
   else { u32 e2=pt[cur][pg+1],p2=((e2&~0xfff)-P)>>12; x=acc(2,a+0xffd,0); if((e&1)&&(e2&1)){ u32 w=ph|0x5500|p2<<16|0x77000000; if(faults!=f||x!=w)bad("across",a,x,w); } else if(faults==f)bad("across no fault",a,e,e2); }
   if(faults!=f)nf++; } }
 s("ok "); h(tot); h(nf); h(faults); out('\n'); quit(0); }
u32 stk[4096]; asm(".globl _start\n_start: cli; mov $stk+16384,%esp; call go");
