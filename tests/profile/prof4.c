/* counts instructions per block; at exit writes "pc insns execs" */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>
#include <unistd.h>
#include <qemu-plugin.h>
QEMU_PLUGIN_EXPORT int qemu_plugin_version = QEMU_PLUGIN_VERSION;

#define SL (4u<<20)
#define JB 0x20000000ull
#define JN (16u<<20)
static struct qemu_plugin_scoreboard *sb,*sb2,*sj; static const char *out="/tmp/prof.txt";
static unsigned char jn[JN]; static uint64_t jlo=~0ull,jhi;
static void tr(qemu_plugin_id_t id, struct qemu_plugin_tb *tb){
  uint64_t pc=qemu_plugin_tb_vaddr(tb); size_t n=qemu_plugin_tb_n_insns(tb); uint64_t slot;
  if(pc<(SL-8)*4) slot=pc/4; else slot=(pc>=0x20000000&&pc<0x30000000)?SL-1:SL-2;
  qemu_plugin_u64 e={sb,slot*8}; if(pc>=0x3c000000&&pc<0x40000000+0x3c000000){} if(pc>=0x3f000000&&pc<0x43000000){e.score=sb2;e.offset=((pc-0x3f000000)/16)*8;}
  if(pc>=JB&&pc<JB+JN*4ull){e.score=sj;e.offset=((pc-JB)/4)*8; jn[(pc-JB)/4]=n; if(pc<jlo)jlo=pc; if(pc+n*4>jhi)jhi=pc+n*4;}
  qemu_plugin_register_vcpu_tb_exec_inline_per_vcpu(tb,QEMU_PLUGIN_INLINE_ADD_U64,e,getenv("PROF_N")?1:n);
}
static void fin(qemu_plugin_id_t id, void*u);
static void one(int v,FILE*f){ for(uint64_t i=0;i<SL;i++){qemu_plugin_u64 e={sb,i*8}; uint64_t x=qemu_plugin_u64_get(e,v); if(x) fprintf(f,"%llx %llu\n",(long long)(i==SL-1?0xffffffff:i==SL-2?0xfffffffe:i*4),(long long)x);}
 for(uint64_t i=0;i<SL;i++){qemu_plugin_u64 e={sb2,i*8}; uint64_t x=qemu_plugin_u64_get(e,v); if(x) fprintf(f,"L%llx %llu\n",(long long)(0x3f000000+i*16),(long long)x);}
 for(uint64_t i=0;i<JN;i++){qemu_plugin_u64 e={sj,i*8}; uint64_t x=qemu_plugin_u64_get(e,v); if(x) fprintf(f,"J%llx %llu\n",(long long)(JB+i*4),(long long)x);} }
static void fin2(qemu_plugin_id_t id, void*u){ if(getenv("PROF_MEM")){ FILE*f=fopen(getenv("PROF_MEM"),"wb"); char b2[400];  sprintf(b2,"%s.n",getenv("PROF_MEM")); FILE*g=fopen(b2,"wb"); fwrite(jn,1,JN,g); fclose(g); char*m=(char*)(uintptr_t)strtoull(getenv("PROF_BASE")?getenv("PROF_BASE"):"0",0,16); fwrite(m+JB,1,jhi-JB,f); fclose(f);}  char b[300]; for(int v=0;v<qemu_plugin_num_vcpus();v++){ sprintf(b,"%s.%d",out,v); FILE*f=fopen(b,"w"); one(v,f); fclose(f);} fin(id,u);}
static void fin(qemu_plugin_id_t id, void*u){ FILE*f=fopen(out,"w"); for(uint64_t i=0;i<SL;i++){qemu_plugin_u64 e={sb,i*8}; uint64_t v=qemu_plugin_u64_sum(e); if(v) fprintf(f,"%llx %llu\n",(long long)(i==SL-1?0xffffffff:i==SL-2?0xfffffffe:i*4),(long long)v);} for(uint64_t i=0;i<SL;i++){qemu_plugin_u64 e={sb2,i*8}; uint64_t v=qemu_plugin_u64_sum(e); if(v) fprintf(f,"L%llx %llu\n",(long long)(0x3f000000+i*16),(long long)v);} for(uint64_t i=0;i<JN;i++){qemu_plugin_u64 e={sj,i*8}; uint64_t v=qemu_plugin_u64_sum(e); if(v) fprintf(f,"J%llx %llu\n",(long long)(JB+i*4),(long long)v);} fclose(f);}
static void*skip(void*a){ sleep(atoi(getenv("PROF_SKIP"))); for(int v=0;v<qemu_plugin_num_vcpus();v++){ for(uint64_t i=0;i<SL;i++){qemu_plugin_u64 e={sb,i*8},f={sb2,i*8}; if(qemu_plugin_u64_get(e,v))qemu_plugin_u64_set(e,v,0); if(qemu_plugin_u64_get(f,v))qemu_plugin_u64_set(f,v,0);} for(uint64_t i=0;i<JN;i++){qemu_plugin_u64 e={sj,i*8}; if(qemu_plugin_u64_get(e,v))qemu_plugin_u64_set(e,v,0);} } return 0;}
QEMU_PLUGIN_EXPORT int qemu_plugin_install(qemu_plugin_id_t id,const qemu_info_t*info,int argc,char**argv){ if(getenv("PROF_OUT"))out=getenv("PROF_OUT"); sb=qemu_plugin_scoreboard_new(SL*8); sb2=qemu_plugin_scoreboard_new(SL*8); sj=qemu_plugin_scoreboard_new(JN*8ull); qemu_plugin_register_vcpu_tb_trans_cb(id,tr); qemu_plugin_register_atexit_cb(id,fin2,NULL); if(getenv("PROF_SKIP")){pthread_t t;pthread_create(&t,0,skip,0);} return 0;}
