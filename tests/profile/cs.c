/* cs.c: caches and TLBs of a Cortex-A9 (i.MX6) and a Cortex-A72 (Pi 4) under one thread, after CS_SKIP s, for CS_G G instructions */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <qemu-plugin.h>
QEMU_PLUGIN_EXPORT int qemu_plugin_version = QEMU_PLUGIN_VERSION;
typedef struct { int sets,ways,sh; uint32_t *t; uint8_t *n; uint64_t acc,miss; } C;
static void mk(C*c,int bytes,int ways,int line){ c->ways=ways; c->sh=__builtin_ctz(line); c->sets=bytes/ways/line; c->t=malloc(c->sets*ways*4); memset(c->t,255,c->sets*ways*4); }
/* move-to-front LRU */
static inline int look(C*c,uint32_t l){ uint32_t*s=c->t+(size_t)(l%c->sets)*c->ways; int i; c->acc++; if(s[0]==l)return 1; for(i=1;i<c->ways;i++) if(s[i]==l){ memmove(s+1,s,i*4); s[0]=l; return 1;} c->miss++; memmove(s+1,s,(c->ways-1)*4); s[0]=l; return 0; }
static inline uint32_t phys(uint32_t a){ uint32_t p=a>>12; p=(p*2654435761u); p^=p>>15; return (p<<12)|(a&4095);} /* pages scattered */
typedef struct { const char*nm; C i,d,l2,ut,dt,tlb,tlb64,tlb1m; uint64_t l2i,l2d,ti,td; } M;
static M a9,a72; static volatile int on; static int cpu=3; static uint64_t ins,lim=2000000000ull,skip; static uint64_t jl2i,jl2d;
/* where the L2 misses are: by 1 MB of address */
static uint64_t wh[2][4096],ac[2][4096];
static inline void acc(M*m,uint32_t a,int isd,int first){
  int k=0; C*l1=isd?&m->d:&m->i; if(!look(l1,a>>l1->sh)){ uint32_t p=phys(a); if(!look(&m->l2,p>>m->l2.sh)){ if(isd)m->l2d++; else m->l2i++; if(first)wh[isd][a>>20]++; } }
  if(!look(isd?&m->dt:&m->ut,a>>12)){ if(!look(&m->tlb,a>>12)){ if(isd)m->td++; else m->ti++; } look(&m->tlb64,a>>16); look(&m->tlb1m,a>>20);} (void)k; }
static void done(void);
static void mem(unsigned v,qemu_plugin_meminfo_t i,uint64_t va,void*u){ if(!on||v!=cpu)return; ac[1][(uint32_t)va>>20]++; acc(&a9,va,1,1); acc(&a72,va,1,0); }
static void ex(unsigned v,void*u){ if(!on||v!=cpu)return; uint64_t x=(uint64_t)(uintptr_t)u; uint32_t pc=x&0xffffffff; int n=x>>32; ins+=n; ac[0][pc>>20]+=n; for(uint32_t a=pc&~31u;a<pc+n*4;a+=32)acc(&a9,a,0,1); for(uint32_t a=pc&~63u;a<pc+n*4;a+=64)acc(&a72,a,0,0); if(ins>lim){on=0;done();_exit(0);} }
static void tr(qemu_plugin_id_t id,struct qemu_plugin_tb*tb){ uint64_t pc=qemu_plugin_tb_vaddr(tb); size_t n=qemu_plugin_tb_n_insns(tb);
  qemu_plugin_register_vcpu_tb_exec_cb(tb,ex,QEMU_PLUGIN_CB_NO_REGS,(void*)(uintptr_t)((uint64_t)n<<32|(uint32_t)pc));
  for(size_t i=0;i<n;i++) qemu_plugin_register_vcpu_mem_cb(qemu_plugin_tb_get_insn(tb,i),mem,QEMU_PLUGIN_CB_NO_REGS,QEMU_PLUGIN_MEM_RW,0); }
static void pm(FILE*f,M*m){ double k=ins/1000.0; fprintf(f,"%s per 1000 instructions: L1I miss %.2f L1D miss %.2f (of %.0f accesses) | L2 miss I %.2f D %.2f | uTLB miss I %.2f D %.2f | main TLB miss I %.2f D %.2f, with 64K pages %.2f, with 1M %.2f\n",m->nm,m->i.miss/k,m->d.miss/k,m->d.acc/k,m->l2i/k,m->l2d/k,m->ut.miss/k,m->dt.miss/k,m->ti/k,m->td/k,m->tlb64.miss/k,m->tlb1m.miss/k); }
static void done(void){ FILE*f=fopen(getenv("CS_OUT"),"w"); fprintf(f,"%.2f G instructions\n",ins/1e9); pm(f,&a9); pm(f,&a72); for(int d=0;d<2;d++){ uint64_t T=0; for(int i=0;i<4096;i++)T+=wh[d][i]; for(int r=0;r<12;r++){int b=0;for(int i=0;i<4096;i++)if(wh[d][i]>wh[d][b])b=i; if(!wh[d][b])break; fprintf(f,"%s %03xxxxxx %5.1f%% of L2 misses, accesses %.1fM\n",d?"D":"I",b,100.0*wh[d][b]/T,ac[d][b]/1e6); wh[d][b]=0;} } fclose(f);}
static void*go(void*a){ sleep(skip); on=1; return 0; }
QEMU_PLUGIN_EXPORT int qemu_plugin_install(qemu_plugin_id_t id,const qemu_info_t*info,int argc,char**argv){
  a9.nm="A9 "; mk(&a9.i,32768,4,32); mk(&a9.d,32768,4,32); mk(&a9.l2,1<<20,16,32); mk(&a9.ut,32*4096,32,4096); mk(&a9.dt,32*4096,32,4096); mk(&a9.tlb,128*4096,2,4096); mk(&a9.tlb64,128*4096,2,4096); mk(&a9.tlb1m,128*4096,2,4096);
  a72.nm="A72"; mk(&a72.i,49152,3,64); mk(&a72.d,32768,2,64); mk(&a72.l2,1<<20,16,64); mk(&a72.ut,48*4096,48,4096); mk(&a72.dt,32*4096,32,4096); mk(&a72.tlb,1024*4096,4,4096); mk(&a72.tlb64,1024*4096,4,4096); mk(&a72.tlb1m,1024*4096,4,4096);
  skip=atoi(getenv("CS_SKIP")); if(getenv("CS_G"))lim=atof(getenv("CS_G"))*1e9; if(getenv("CS_CPU"))cpu=atoi(getenv("CS_CPU")); qemu_plugin_register_vcpu_tb_trans_cb(id,tr); pthread_t t; pthread_create(&t,0,go,0); return 0; }
