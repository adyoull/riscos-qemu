/* stk.c: a bare PC program for the reads and writes QEMU's own helpers make: interrupts, IRET, far calls, call gates, changes of privilege,
   LSS and LES, with the stacks, TSS stacks and descriptor tables at any address, across the ends of pages that aren't next to each other in
   memory, and off the end of the last one. Prints sums of all it saw: the same from any correct PC. Multiboot; gcc -m32; SEED, ROUNDS by -D */
typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
__attribute__((section(".mb"),used)) const u32 mb[3]={0x1BADB002,0,-0x1BADB002};
#define V 0x40000000u   /* 8 pages of stacks, then a hole */
#define P 0x01000000u
static u32 pd[1024] __attribute__((aligned(4096))), low[4][1024] __attribute__((aligned(4096))), pt[1024] __attribute__((aligned(4096))), pp[1024] __attribute__((aligned(4096)));
static u32 idt[512] __attribute__((aligned(8))); static u8 gdtmem[8192+64]; static u32 tss[26]; static u32 r=SEED; volatile u32 sum;
static u32 rnd(void){ r=r*1664525u+1013904223u; return (r>>8)^(r<<5&0xff000000); }
static void out(u8 c){ asm volatile("outb %0,%%dx"::"a"(c),"d"(0x3f8)); }
static void s(const char*p){ while(*p)out(*p++); } static void h(u32 x){ for(int i=28;i>=0;i-=4)out("0123456789abcdef"[x>>i&15]); out(' '); }
static void quit(int v){ asm volatile("outb %%al,%%dx"::"a"(v),"d"(0xf4)); for(;;); }
#define MIX(x) (sum=(sum<<5|sum>>27)*0x9e3779b1u+(x))
volatile u32 saved, kind; extern u8 back[], ui40[], pfh[], gate[], ucode[], ulcall[], farf[];
/* int 40h: note the frame, and go back by IRET (from ring 0) or to the C code (from ring 3) */
void note(u32*f,int n){ for(int i=0;i<n;i++)MIX(i==2||i==0?f[i]&~0x10000u:f[i]); }
void notef(u32*f){ u32 a; asm volatile("mov %%cr2,%0":"=r"(a)); MIX(a); MIX(f[0]); }
asm(".globl ui40\nui40: pusha; mov %ss,%eax; mov %esp,%ebx; lea 32(%esp),%eax; mov $3,%ecx; testl $3,36(%esp); jz 1f; mov $5,%ecx\n1: mov $tstk+4096,%esp; push %ebx; push %ecx; push %ecx; push %eax; call note; add $8,%esp; pop %ecx; pop %ebx; mov %ebx,%esp; cmp $5,%ecx; je 2f; popa; iret\n2: mov $0x10,%eax; mov %eax,%ds; mov %eax,%es; jmp back\n"
 ".globl pfh\npfh: mov %esp,%eax; mov $tstk+4096,%esp; push %eax; call notef; mov $0x10,%eax; mov %eax,%ds; mov %eax,%es; mov %eax,%ss; jmp back\n"
 ".globl gate\ngate: mov %esp,%eax; mov $tstk+4096,%esp; push $6; push %eax; call note; mov $0x10,%eax; mov %eax,%ds; mov %eax,%es; jmp back\n"
 ".globl farf\nfarf: mov (%esp),%eax; lret\n.globl ucode\nucode: int $0x40\n.globl ulcall\nulcall: push $0x1234567; push $0x89abcde; lcall $0x38,$0\n");
u8 tstk[4096] __attribute__((aligned(16)));
/* op, its stack, and an operand's address */
extern u32 go1(u32 op,u32 sp,u32 a); asm(".globl go1\ngo1: push %ebx; push %esi; push %edi; push %ebp; mov %esp,saved; mov 20(%esp),%eax; mov 28(%esp),%ecx; mov 24(%esp),%edx; mov %edx,%esp; xor %edx,%edx\n"
 "cmp $0,%eax; jne 1f; int $0x40; jmp back\n1: cmp $1,%eax; jne 2f; lcall $8,$farf; mov %eax,%edx; jmp back\n2: cmp $2,%eax; jne 3f; lss (%ecx),%esp; mov %esp,%edx; jmp back\n"
 "3: cmp $3,%eax; jne 4f; les (%ecx),%edx; jmp back\n4: iret\n.globl back\nback: mov $0x10,%eax; mov %eax,%ss; mov saved,%esp; mov %eax,%ds; mov %eax,%es; mov %edx,%eax; pop %ebp; pop %edi; pop %esi; pop %ebx; ret");
static void desc(u8*g,int i,u32 base,u32 lim,u32 acc,u32 fl){ u8*d=g+i*8; d[0]=lim;d[1]=lim>>8;d[2]=base;d[3]=base>>8;d[4]=base>>16;d[5]=acc;d[6]=fl<<4|(lim>>16&15);d[7]=base>>24; }
static void tables(void){ u8*g=gdtmem+rnd()%8192; for(int i=0;i<64;i++)g[i]=0; /* at any address */
 desc(g,1,0,0xfffff,0x9a,12); desc(g,2,0,0xfffff,0x92,12); desc(g,3,0,0xfffff,0xfa,12); desc(g,4,0,0xfffff,0xf2,12); desc(g,5,(u32)tss,103,0x89,0);
 u32 a=(u32)gate; g[56]=a;g[57]=a>>8;g[58]=8;g[59]=0;g[60]=2;g[61]=0xec;g[62]=a>>16;g[63]=a>>24;
 struct{u16 l;u32 b;}__attribute__((packed)) gp={63,(u32)g}; asm volatile("lgdt %0; ljmp $8,$1f\n1: mov $0x10,%%eax; mov %%eax,%%ds; mov %%eax,%%es; mov %%eax,%%ss; mov %%eax,%%fs; mov %%eax,%%gs; mov $0x28,%%eax; ltr %%ax"::"m"(gp):"eax","memory");
 for(int i=0;i<48;i++)MIX(g[i]); }
static void w4(u32 a,u32 v){ for(int i=0;i<4;i++)((volatile u8*)a)[i]=v>>i*8; }
void go(void){
 for(int d=0;d<4;d++){ for(int i=0;i<1024;i++)low[d][i]=(d*1024+i)<<12|7; pd[d]=(u32)low[d]|7; }
 for(int i=0;i<1024;i++)pp[i]=(P+i*4096)|7; pd[P>>22]=(u32)pp|7; for(int i=0;i<8;i++)pt[i]=(P+(i*5+3)%8*8192)|7; pd[V>>22]=(u32)pt|7;
 for(int i=0;i<256;i++){ u32 a=i==14?(u32)pfh:(u32)ui40; idt[i*2]=(a&0xffff)|0x80000; idt[i*2+1]=(a&0xffff0000)|(i==14?0x8e00:0xee00); }
 tss[2]=0x10; tss[25]=104<<16; tables(); struct{u16 l;u32 b;}__attribute__((packed)) ip={2047,(u32)idt}; asm volatile("lidt %0"::"m"(ip));
 asm volatile("mov %0,%%cr3"::"r"(pd)); { u32 c; asm volatile("mov %%cr0,%0":"=r"(c)); c|=0x80010000; asm volatile("mov %0,%%cr0; jmp 1f; 1:"::"r"(c)); }
 for(u32 n=0;n<ROUNDS;n++){
  u32 op=rnd()%8, sp=V+256+rnd()%(8*4096-256), a; if(rnd()%2)sp=V+4096*(1+rnd()%7)+rnd()%33-16; if(rnd()%8==0)sp=V+32768-rnd()%24;
  if(rnd()%16==0)tables();
  tss[1]=V+256+rnd()%(8*4096-300); if(rnd()%2)tss[1]=V+4096*(1+rnd()%7)+rnd()%33-16;
  for(int i=0;i<24;i++)if(sp+i<V+32768)((u8*)sp)[i]=rnd();
  switch(op){ case 0: case 1: MIX(go1(op,sp,0)); break;
   case 2: case 3: a=V+rnd()%(8*4096-8); if(rnd()%2)a=V+4096*(1+rnd()%8)-rnd()%7; if(a+6<=V+32768){ w4(a,rnd()); ((u8*)a)[4]=op==2?0x10:0x23; ((u8*)a)[5]=0; } MIX(go1(op,V+4096+rnd()%4096,a)); break;
   default: a=sp; if(a+20<=V+32768){ u32 us=V+256+rnd()%(8*4096-300); if(rnd()%2)us=V+4096*(1+rnd()%7)+rnd()%17-8; w4(a,op&1?(u32)ulcall:(u32)ucode); w4(a+4,0x1b); w4(a+8,2); w4(a+12,us); w4(a+16,0x23); }
     else { u32 k=(V+32768-a)&~0u; if(k>4)w4(a,(u32)ucode); if(k>8)w4(a+4,0x1b); if(k>12)w4(a+8,2); if(k>16)w4(a+12,V+4096); }
     go1(4,a,0); }
  if(n%(ROUNDS/16)==ROUNDS/16-1){ for(u32 i=0;i<8*4096;i+=4)MIX(*(u32*)(V+i)); h(sum); } }
 s("done\n"); quit(0); }
u32 stk[4096] __attribute__((aligned(16))); asm(".globl _start\n_start: cli; mov $stk+16384,%esp; call go");
