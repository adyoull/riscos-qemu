/* x87-fast.h against this PC's own x87 */
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
typedef struct {uint64_t low; uint16_t high;} floatx80;
#define clz64(x) __builtin_clzll(x)
#include "x87-fast.h"
static uint64_t s=88172645463325252ull; static uint64_t R(void){s^=s<<13;s^=s>>7;s^=s<<17;return s;}
static long double L(floatx80 a){long double l=0;memcpy(&l,&a,10);return l;}
static floatx80 X(long double l){floatx80 a={0};memcpy(&a,&l,10);return a;}
static bool same(floatx80 a,floatx80 b){return a.low==b.low&&a.high==b.high;}
static floatx80 rnd(void){floatx80 a; uint64_t r=R(); int k=r&15; a.low=R(); 
 if(k<4)a.low&=~0x7ffull; else if(k<7)a.low&=~((1ull<<40)-1); else if(k==7)a.low=~0ull<<(R()&63); else if(k==8)a.low=(1ull<<(R()&63))|(R()&1); else if(k==9) a.low=X87_TOP|0x400|(R()&0x800); else if (k==10) a.low=X87_TOP|(1ull<<39)|((R()&1)<<40);
 a.low|=X87_TOP; int w=(r>>8)&15; int e= w<8?0x3fff+(int)(R()%7)-3: w<12?0x3fff+(int)(R()%160)-80: w<13?0x3fff+(int)(R()%2200)-1100: w==13?(int)(R()%0x7fff): w==14? (R()&1?1+(int)(R()%3):(int)0x7ffe - (int)(R()%3)):0x3fff + (int)(R()%70);
 a.high=e|((r>>20&1)<<15); if(e==0)a.low&=~X87_TOP; if((r>>24&63)==0){a.low=0;a.high&=0x8000;} if((r>>30&255)==0){a.high|=0x7fff;} return a;}
#define OP2(ins) ({long double x=L(a),y=L(b),z; unsigned short sw; asm volatile("fnclex; " ins "; fnstsw %1":"=t"(z),"=a"(sw):"0"(x),"u"(y)); st=sw; X(z);})
int main(int c,char**v){long n=atol(v[1]); long done[12]={0},tot[12]={0}; int drops[6]={0,11,40,64,64+11,64+40}; unsigned short cws[6]={0x37f,0x27f,0x07f,0xf7f,0xe7f,0xc7f};
 for(long i=0;i<n;i++){ int p=R()%6; unsigned d=drops[p]; unsigned short cw=cws[p]; asm volatile("fldcw %0"::"m"(cw)); unsigned st; bool inx; floatx80 r,h; floatx80 a=rnd(),b=rnd(); if((R()&31)==0){b=a; if(R()&1)b.high^=0x8000; if(R()&1)b.low^=1;}
 #define CHK(k,call,hw,ck) tot[k]++; inx=false; if(call){done[k]++; h=hw; if(!same(r,h)||(ck&&inx!=!!(st&0x20))||(st&0x1d)){printf("BAD op%d drop %u a %04x %016lx b %04x %016lx got %04x %016lx want %04x %016lx sw %x inx %d\n",k,d,a.high,a.low,b.high,b.low,r.high,r.low,h.high,h.low,st,inx); return 1;}}
 CHK(0,x87_mul(a,b,d,&r,&inx),OP2("fmul %%st(1),%%st"),1)
 CHK(1,x87_add(a,b,0,d,&r,&inx),OP2("fadd %%st(1),%%st"),1)
 CHK(2,x87_add(a,b,0x8000,d,&r,&inx),OP2("fsub %%st(1),%%st"),1)
 CHK(3,x87_div(a,b,d,&r,&inx),OP2("fdiv %%st(1),%%st"),1)
 CHK(3,x87_div_host(a,b,d,&r),OP2("fdiv %%st(1),%%st"),0)
 CHK(4,x87_sqrt(a,d,&r),OP2("fsqrt"),0)
 uint64_t u; uint32_t w; double D; float F; long double la=L(a),lb=L(b); unsigned short sw;
 tot[5]++; inx=false; if(x87_to_f64(a,d,&u,&inx)){done[5]++; asm volatile("fldt %2; fnclex; fstpl %0; fnstsw %1":"=m"(D),"=a"(sw):"m"(la)); if(memcmp(&D,&u,8)||inx!=!!(sw&0x20)||(sw&0x1d)){printf("BAD f64 %04x %016lx got %lx sw %x\n",a.high,a.low,u,sw);return 1;}}
 tot[6]++; inx=false; if(x87_to_f32(a,d,&w,&inx)){done[6]++; asm volatile("fldt %2; fnclex; fstps %0; fnstsw %1":"=m"(F),"=a"(sw):"m"(la)); if(memcmp(&F,&w,4)||inx!=!!(sw&0x20)||(sw&0x1d)){printf("BAD f32\n");return 1;}}
 u=R(); if(R()&1)u&=~0x7ff0000000000000ull; tot[7]++; if(x87_from_f64(u,&r)){done[7]++; memcpy(&D,&u,8); asm volatile("fldl %1; fstpt %0":"=m"(lb):"m"(D)); if(!same(r,X(lb))){printf("BAD from64\n");return 1;}}
 w=R(); tot[8]++; if(x87_from_f32(w,&r)){done[8]++; memcpy(&F,&w,4); asm volatile("flds %1; fstpt %0":"=m"(lb):"m"(F)); if(!same(r,X(lb))){printf("BAD from32\n");return 1;}}
 int q; lb=L(b); tot[9]++; if(x87_compare(a,b,&q)){done[9]++; int z=la<lb?-1:la>lb?1:la==lb?0:2; if(z!=q){printf("BAD cmp\n");return 1;}}
 for(int ch=0;ch<2;ch++){ long I,J; unsigned short c2=(cw&~0xc00)|(ch?0xc00:0); tot[10+ch]++; inx=false; if(x87_to_int(a,ch,&I,&inx)){done[10+ch]++; asm volatile("fldt %2; fnclex; fldcw %3; fistpll %0; fnstsw %1":"=m"(J),"=a"(sw):"m"(la),"m"(c2)); if(I!=J||inx!=!!(sw&0x20)||(sw&0x1d)){printf("BAD int %d %04x %016lx got %ld want %ld sw %x\n",ch,a.high,a.low,I,J,sw);return 1;}}}
 }
 const char*nm[]={"mul","add","sub","div","sqrt","to64","to32","from64","from32","cmp","int","chop"}; for(int k=0;k<12;k++)printf("%s %.0f%% ",nm[k],100.0*done[k]/tot[k]); puts("all agree");}
