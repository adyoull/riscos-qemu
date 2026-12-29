/* smc.c: a bare PC program that keeps changing the operands (and now and then the operations) of code that it runs, and checks each run against
   its own idea of what the bytes mean. Multiboot; answers on the serial port. gcc -m32; SEED and ROUNDS by -D */
typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16; typedef int i32;
__attribute__((section(".mb"),used)) const u32 mb[3]={0x1BADB002,0,-0x1BADB002};
static u32 r=SEED; static u32 rnd(void){ r=r*1664525u+1013904223u; return (r>>8)^(r<<5&0xff000000); }
static void out(u8 c){ asm volatile("outb %0,%%dx"::"a"(c),"d"(0x3f8)); }
static void s(const char*p){ while(*p)out(*p++); } static void h(u32 x){ for(int i=28;i>=0;i-=4)out("0123456789abcdef"[x>>i&15]); out(' '); }
static void quit(int v){ asm volatile("outb %%al,%%dx"::"a"(v),"d"(0xf4)); for(;;); }
#define TB 0x3000u                      /* the table's address: 256 words, below 64K for 16-bit addresses */
#define MID (TB+512)
#define PROGS 12
#define MAXI 40
static u8 area[PROGS*8192] __attribute__((aligned(4096)));
struct ins { u8*p; u8 type,len,op,oplen,op2,op2len; };          /* where its operands are */
static struct prog { u8*at; int n; struct ins i[MAXI]; } pr[PROGS];
static u32 val(u8*p,int n){ return n==1?(u32)(signed char)*p:n==2?*(u16*)p:*(u32*)p; }
static u32 disp(void){ return (rnd()%128-64)*4; }
static int build(struct ins*q,u8*p,int last){ static const u8 g8[6]={0,1,2,4,5,6},alu[6]={0,1,4,5,6,7}; u32 t=rnd()%15,g=rnd()%3; u8*b=p; q->p=p; q->type=t; q->op2len=0;
#define B(x) *b++=x
#define W(x) (*(u32*)b=(x),b+=4)
#define OP(n) (q->op=b-p,q->oplen=n)
#define OP2(n) (q->op2=b-p,q->op2len=n)
 if(last&&t==13)t=q->type=0;
 switch(t){
 case 0: B(0xb8+g); OP(4); W(rnd()); break;
 case 1: B(0xb0+g8[rnd()%6]); OP(1); B(rnd()); break;
 case 2: B(0x83); B(0xc0|alu[rnd()%6]<<3|g); OP(1); B(rnd()); break;
 case 3: B(0x81); B(0xc0|alu[rnd()%6]<<3|g); OP(4); W(rnd()); break;
 case 4: B(0x80); B(0xc0|alu[rnd()%6]<<3|g8[rnd()%6]); OP(1); B(rnd()); break;
 case 5: B(0x8b); B(0x05|g<<3); OP(4); W(MID+disp()); break;
 case 6: B(0x8b); B(0x43|g<<3); OP(1); B(disp()/2); break;
 case 7: B(0x8b); B(0x83|g<<3); OP(4); W(disp()); break;
 case 8: B(0x03); B(0x44|g<<3); B(0xbb); OP(1); B(disp()/2); break;                    /* add r,[ebx+edi*4+d8] */
 case 9: B(0xa1); OP(4); W(MID+disp()); break;
 case 10: B(0x83); B(0x83|alu[rnd()%5]<<3); OP(4); W(disp()); OP2(1); B(rnd()); break; /* op [ebx+d32],i8 */
 case 11: B(0xc6); B(0x43); OP(1); B(disp()/2); OP2(1); B(rnd()); break;
 case 12: B(0x67); B(0x8d); B(0x87|g<<3); OP(2); *(u16*)b=rnd(); b+=2; break;          /* lea r,[bx+d16] */
 case 13: B(0xc7); B(0x05); W(0); OP(4); W(rnd()); W(0); b-=4; break;                   /* mov [the next one's operand],i32: see link */
 case 14: B(0x66); B(0x81); B(0xc0|alu[rnd()%6]<<3|g); OP(2); *(u16*)b=rnd(); b+=2; break;
 }
 q->len=b-p; return q->len; }
static void make(struct prog*P,int k){ u8*b=P->at=area+k*8192+(rnd()%3?rnd()%2048:4096-rnd()%200); P->n=4+rnd()%(MAXI-4);
 for(int i=0;i<P->n;i++){ b+=build(&P->i[i],b,i==P->n-1); if(i&&P->i[i-1].type==13){ struct ins*q=&P->i[i]; b=q->p; q->type=0; q->op=1; q->oplen=4; q->op2len=0; q->len=5; b[0]=0xb8+rnd()%3; *(u32*)(b+1)=rnd(); *(u32*)(P->i[i-1].p+2)=(u32)(b+1); b+=5; }
  *b++=0x83; *b++=0xd6; *b++=0; /* adc $0,%esi */ } *b++=0xc3; }
/* registers: eax ecx edx esi; ebx = MID, edi = 5 */
static u32 R[4]; static int cf;
extern void call(void*f,u32*reg); asm("call: push %ebx; push %esi; push %edi; push %ebp; mov 20(%esp),%edi; mov 24(%esp),%ebp; mov (%ebp),%eax; mov 4(%ebp),%ecx; mov 8(%ebp),%edx; mov 12(%ebp),%esi; mov $0x3200,%ebx; mov %edi,callat; mov $5,%edi; clc; call *callat; mov %eax,(%ebp); mov %ecx,4(%ebp); mov %edx,8(%ebp); mov %esi,12(%ebp); pop %ebp; pop %edi; pop %esi; pop %ebx; ret"); void*callat;
static u32 alu(int o,u32 a,u32 b,int bits){ u32 m=bits==32?~0u:(1u<<bits)-1,x; a&=m; b&=m; cf=0; switch(o){ case 0: x=(a+b)&m; cf=x<a; return x; case 1: return a|b; case 4: return a&b; case 5: cf=a<b; return (a-b)&m; case 6: return a^b; default: cf=a<b; return a; } }
static u8 M[1024]; /* the model's table */
static u8*mm(u32 a){ return M+(a-TB); }
static void model(struct prog*P,u32*x){ for(int i=0;i<P->n;i++){ struct ins*q=&P->i[i]; u8*b=q->p; u32 v=val(b+q->op,q->oplen),g; 
 switch(q->type){
 case 0: x[b[0]&3]=v; break;
 case 1: g=b[0]&7; ((u8*)&x[g&3])[g>>2]=v; break;
 case 2: case 3: x[b[1]&3]=alu(b[1]>>3&7,x[b[1]&3],v,32); break;
 case 4: { u8*z=(u8*)&x[b[1]&3]+(b[1]>>2&1); *z=alu(b[1]>>3&7,*z,v,8); break; }
 case 5: x[b[1]>>3&3]=*(u32*)mm(v); break;
 case 6: case 7: x[b[1]>>3&3]=*(u32*)mm(MID+v); break;
 case 8: g=b[1]>>3&3; x[g]=alu(0,x[g],*(u32*)mm(MID+20+v),32); break;
 case 9: x[0]=*(u32*)mm(v); break;
 case 10: *(u32*)mm(MID+v)=alu(b[1]>>3&7,*(u32*)mm(MID+v),val(b+q->op2,1),32); break;
 case 11: *mm(MID+v)=b[q->op2]; break;
 case 12: x[b[2]>>3&3]=(MID+v)&0xffff; break;
 case 13: *(u32*)(P->i[i+1].p+1)=v; break;
 case 14: { u16*z=(u16*)&x[b[2]&3]; *z=alu(b[2]>>3&7,*z,v,16); break; }
 } u32 o=x[3]; x[3]+=cf; cf=x[3]<o; } }
static int isaddr(struct ins*q){ return q->type>=5&&q->type<=11; }
static void change(struct prog*P){ struct ins*q=&P->i[rnd()%P->n]; u8*o=q->p+q->op; int n=q->oplen;
 if(isaddr(q)){ if(q->op2len&&rnd()%2){ q->p[q->op2]=rnd(); return; }
  u32 d=q->type==5||q->type==9?MID+disp():q->oplen==1?disp()/2:disp();
  if(n==1)*o=d; else if(rnd()%3==0){ /* the low byte alone, or the low half */ d=(*(u32*)o&~0x7f)|(rnd()&0x7c); if(rnd()%2)*o=d; else *(u16*)o=d; } else *(u32*)o=d; return; }
 switch(rnd()%8){ case 0: if(q->type==2||q->type==3){ static const u8 a[6]={0,1,4,5,6,7}; q->p[1]=(q->p[1]&0xc7)|a[rnd()%6]<<3; return; } /* another operation; fall through */
 case 1: { int k=rnd()%n; o[k]=o[k]; return; } /* what it is already */
 case 2: *o=rnd(); return;
 case 3: o[n-1]=rnd(); return;
 case 4: if(n>=2){ *(u16*)(o+rnd()%(n-1))=rnd(); return; } *o=rnd(); return;
 case 5: { u32 w=*(u32*)(o+n-4); u8*z=(u8*)&w; z[3]=rnd(); *(u32*)(o+n-4)=w; return; } /* four bytes that end with the operand: the opcode's too for a short one */
 default: if(n==1)*o=rnd(); else if(n==2)*(u16*)o=rnd(); else *(u32*)o=rnd(); } }
void go(void){ u32 tot=0; u32*t=(u32*)TB; for(int i=0;i<256;i++)t[i]=((u32*)M)[i]=rnd(); for(int k=0;k<PROGS;k++)make(&pr[k],k);
 for(u32 n=0;n<ROUNDS;n++){ int k=rnd()%PROGS; struct prog*P=&pr[k]; if(rnd()%3000==0)make(P,k); struct ins*hot=&P->i[rnd()%P->n]; (void)hot;
  int c=rnd()%4; while(c--)change(P);
  for(int w=1+rnd()%3;w--;){ u32 a[4],b[4],code[4]; for(int i=0;i<4;i++)a[i]=b[i]=rnd(); (void)code; cf=0;
   /* the model first, on the bytes as they are; what it writes in the code (13) is then written again by the code itself, so undo it */
   u32 old[MAXI]; for(int i=0;i<P->n;i++)if(P->i[i].type==13)old[i]=*(u32*)(P->i[i+1].p+1);
   model(P,b); int cb=cf; for(int i=0;i<P->n;i++)if(P->i[i].type==13)*(u32*)(P->i[i+1].p+1)=old[i];
   call(P->at,a); (void)cb; tot++;
   for(int i=0;i<4;i++)if(a[i]!=b[i]){ s("WRONG register "); h(i); h(a[i]); h(b[i]); s("round "); h(n); h(k); for(u8*z=P->at;z<P->i[P->n-1].p+16;z++){ if(!((z-P->at)&31))out('\n'); out("0123456789abcdef"[*z>>4]); out("0123456789abcdef"[*z&15]); } out('\n'); quit(1); }
   for(int i=0;i<256;i++)if(t[i]!=((u32*)M)[i]){ s("WRONG memory "); h(i); h(t[i]); h(((u32*)M)[i]); s("round "); h(n); out('\n'); quit(1); } } }
 s("ok "); h(tot); out('\n'); quit(0); }
u32 stk[4096]; asm(".globl _start\n_start: cli; mov $stk+16384,%esp; call go");
