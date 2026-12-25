#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
static void h(int s){ signal(s,SIG_DFL); sigset_t m; write(2,"handler\n",8); sigemptyset(&m); sigaddset(&m,s); sigprocmask(SIG_UNBLOCK,&m,0); raise(s);}
int main(int c,char**v){ freopen(c>1?v[1]:"/SDFS::ePic.$/Test/QEMU/sge","w",stderr); setvbuf(stderr,0,_IONBF,0);
 fprintf(stderr,"start %d fd %d\n",c,fileno(stderr)); dup2(fileno(stderr),2);
 if(c>2){signal(SIGABRT,h);signal(SIGSEGV,h);signal(SIGBUS,h);}
 if(c>3) abort();
 *(volatile int*)0xfffffff0=1; fprintf(stderr,"carried on\n"); return 3; }
