/* old mixeng against new: include both ways */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>
typedef struct st_sample { int64_t l, r; } st_sample;
typedef void t_sample(st_sample*,const void*,int); typedef void f_sample(void*,const st_sample*,int);
extern t_sample *mixeng_conv[2][2][2][3]; extern f_sample *mixeng_clip[2][2][2][3];
void *st_rate_start(int,int); void st_rate_flow_mix(void*,st_sample*,st_sample*,size_t*,size_t*);
void neon_8888_to_565(uint16_t*,const uint32_t*,int);
extern int force;
static uint32_t rr(void){static uint64_t x=88172645463325252ull;x^=x<<13;x^=x>>7;x^=x<<17;return x>>16;}
int main(int c,char**v){ int on=atoi(v[1]); setenv("QEMU$NEON",on?"1":"0",1); uint64_t h=1469598103934665603ull; 
#define H(p,n) do{const uint8_t*q=(void*)(p);for(size_t i_=0;i_<(n);i_++)h=(h^q[i_])*1099511628211ull;}while(0)
 static int16_t s[4096]; static st_sample a[2048],b[4096]; static int16_t o[8192];
 int rates[]={22050,44100,11025,48000,8000,44101,32000,96000};
 double tm[3]={0};
 for(int it=0;it<600;it++){ for(int i=0;i<4096;i++) s[i]= it&1? rr(): (rr()&3)?rr():(rr()&1?32767:-32768);
  int n=1+rr()%2048; struct timespec t0,t1; clock_gettime(1,&t0); mixeng_conv[1][1][0][1](a,s,n); clock_gettime(1,&t1); tm[0]+=(t1.tv_sec-t0.tv_sec)*1e3+(t1.tv_nsec-t0.tv_nsec)/1e6; H(a,n*16);
  void*r=st_rate_start(rates[it%8],44100); memset(b,0,sizeof b); size_t done=0,tot=0; 
  clock_gettime(1,&t0); while(done<n){ size_t i=1+rr()%300,oo=rr()%200; if(i>n-done)i=n-done; size_t want=i; if(tot+oo>4096)break; st_rate_flow_mix(r,a+done,b+tot,&i,&oo); done+=i; tot+=oo; h=h*31+i*7+oo; if(!i&&!oo&&want==0)break; } clock_gettime(1,&t1); tm[1]+=(t1.tv_sec-t0.tv_sec)*1e3+(t1.tv_nsec-t0.tv_nsec)/1e6;
  H(b,sizeof b); H(r,28); for(int i=0;i<50;i++){b[rr()%4096].l=((int64_t)rr()<<3)-(1ll<<34); b[rr()%4096].r=0x7fffffff-(int)(rr()%3)+1;}
  clock_gettime(1,&t0); mixeng_clip[1][1][0][1](o,b,4096-(it&1)); clock_gettime(1,&t1); tm[2]+=(t1.tv_sec-t0.tv_sec)*1e3+(t1.tv_nsec-t0.tv_nsec)/1e6; H(o,(4096-(it&1))*4); free(r);
 }
 static uint32_t p[1000]; static uint16_t q1[1000],q2[1000]; int bad=0; for(int i=0;i<1000;i++)p[i]=rr(); for(int n=0;n<=1000;n+=37){neon_8888_to_565(q1,p,n);for(int i=0;i<n;i++){uint32_t x=p[i];q2[i]=(x>>8&0xf800)|(x>>5&0x7e0)|(x>>3&0x1f);} bad+=!!memcmp(q1,q2,n*2);}
 printf("neon %d hash %016llx  565 bad %d  ms conv %.1f mix %.1f clip %.1f\n",on,(unsigned long long)h,bad,tm[0],tm[1],tm[2]); }
