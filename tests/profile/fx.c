/* fx.c: in translated code, how often an indirect jump's target isn't the last one, and which stores to the emulated CPU's state are never read.
   A qemu-arm plugin; FX_OUT, FX_SKIP (s), FX_G (G instructions), FX_CPU */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <qemu-plugin.h>
QEMU_PLUGIN_EXPORT int qemu_plugin_version = QEMU_PLUGIN_VERSION;
#define JB 0x20000000u
#define JE 0x30000000u
static int cpu=3; static volatile int on; static uint64_t ins,jins,lim; static int skip;
typedef struct { uint32_t pc,last,last2; uint64_t n,miss; } S;
static S *cur; static uint32_t env; 
#define W 4096
static uint8_t un[W]; static uint64_t st[W],dead[W],ld[W],hld[W],hst[W];
#define TS 1024
static S *sites[1<<20]; static int ns; static pthread_mutex_t mu=PTHREAD_MUTEX_INITIALIZER; static S*bykey[1<<22];
static S*site(uint32_t pc){ uint32_t k=(pc>>2)&((1<<22)-1); pthread_mutex_lock(&mu); S*s=bykey[k]; if(!s||s->pc!=pc){ s=calloc(1,sizeof*s); s->pc=pc; bykey[k]=s; if(ns<(1<<20))sites[ns++]=s;} pthread_mutex_unlock(&mu); return s; }
static void done(void){ FILE*f=fopen(getenv("FX_OUT"),"w"); fprintf(f,"T %llu %llu\n",(long long)ins,(long long)jins); for(int i=0;i<ns;i++) if(sites[i]->n) fprintf(f,"B %x %llu %llu\n",sites[i]->pc,(long long)sites[i]->n,(long long)sites[i]->miss);
 for(int o=0;o<W;o++) if(st[o]|ld[o]|hst[o]|hld[o]) fprintf(f,"E %d %llu %llu %llu %llu %llu\n",o-512,(long long)st[o],(long long)dead[o],(long long)ld[o],(long long)hst[o],(long long)hld[o]); fclose(f); }
static void ex(unsigned v,void*u){ if(v!=cpu||!on)return; uint64_t x=(uint64_t)(uintptr_t)u; uint32_t pc=x; int n=x>>32; if(cur){ cur->n++; if(cur->last!=pc){cur->miss++;cur->last=pc;} cur=0; } ins+=n; if(pc>=JB&&pc<JE)jins+=n; if(ins>lim){on=0;done();_exit(0);} }
static void ind(unsigned v,void*u){ if(v==cpu&&on)cur=u; }
static void envc(unsigned v,qemu_plugin_meminfo_t i,uint64_t va,void*u){ if(v==cpu&&!env){ env=(uint32_t)va-(int)(intptr_t)u; fprintf(stderr,"env %x\n",env);} }
static void mem(unsigned v,qemu_plugin_meminfo_t i,uint64_t va,void*u){ if(v!=cpu||!on)return; uint32_t o=(uint32_t)va-env+512; if(o>=W)return; int n=1<<qemu_plugin_mem_size_shift(i), jit=u!=0;
 if(qemu_plugin_mem_is_store(i)){ if(jit){st[o]++; if(un[o])dead[o]++;} else hst[o]++; for(int k=0;k<n&&o+k<W;k++)un[o+k]=jit; }
 else { if(jit)ld[o]++; else hld[o]++; for(int k=0;k<n&&o+k<W;k++)un[o+k]=0; } }
static void tr(qemu_plugin_id_t id,struct qemu_plugin_tb*tb){ uint32_t pc=qemu_plugin_tb_vaddr(tb); size_t n=qemu_plugin_tb_n_insns(tb); int jit=pc>=JB&&pc<JE;
 qemu_plugin_register_vcpu_tb_exec_cb(tb,ex,QEMU_PLUGIN_CB_NO_REGS,(void*)(uintptr_t)((uint64_t)n<<32|pc));
 for(size_t i=0;i<n;i++){ struct qemu_plugin_insn*in=qemu_plugin_tb_get_insn(tb,i); uint32_t w=0; qemu_plugin_insn_data(in,&w,4);
  if(jit&&(w&0x0ffffff0)==0x012fff10) qemu_plugin_register_vcpu_insn_exec_cb(in,ind,QEMU_PLUGIN_CB_NO_REGS,site(pc+4*i));
  if(jit&&!env&&(w&0x0f3f0000)==0x05060000) { int im=w&4095; if(!(w&(1<<23)))im=-im; qemu_plugin_register_vcpu_mem_cb(in,envc,QEMU_PLUGIN_CB_NO_REGS,QEMU_PLUGIN_MEM_RW,(void*)(intptr_t)im); }
  qemu_plugin_register_vcpu_mem_cb(in,mem,QEMU_PLUGIN_CB_NO_REGS,QEMU_PLUGIN_MEM_RW,(void*)(uintptr_t)jit); } }
static void*go(void*a){ sleep(skip); on=1; return 0; }
QEMU_PLUGIN_EXPORT int qemu_plugin_install(qemu_plugin_id_t id,const qemu_info_t*info,int argc,char**argv){ skip=atoi(getenv("FX_SKIP")); lim=atof(getenv("FX_G"))*1e9; if(getenv("FX_CPU"))cpu=atoi(getenv("FX_CPU")); qemu_plugin_register_vcpu_tb_trans_cb(id,tr); pthread_t t; pthread_create(&t,0,go,0); return 0; }
