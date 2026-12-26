# calls.py N E : per function insns, calls (count-of-entry-block execs from E, scaled by JIT)
import sys,subprocess,bisect,collections
n,e=sys.argv[1:3]
syms=sorted({(int(l.split()[0],16),l.split()[2]) for l in subprocess.check_output(['arm-linux-gnueabihf-nm',n+'.elf'],text=True).splitlines() if len(l.split())==3 and l.split()[1] in 'tTwW' and '$' not in l})
ad=[s[0] for s in syms];st=dict(syms)
def load(f):
    d=collections.Counter();T=0;j=0;en=collections.Counter()
    for l in open(f):
        a,v=l.split();v=int(v);T+=v
        if a[0]=='J' or a=='ffffffff': j+=v;continue
        if a[0]=='L' or a=='fffffffe': d['lib']+=v;continue
        a=int(a,16);d[syms[bisect.bisect_right(ad,a)-1][1]]+=v
        if a in st: en[st[a]]+=v
    return d,en,T,j
d,_,T,j=load(n+'.txt.3');_,en,T2,j2=load(e+'.txt.3')
k='mmu_translate' ; 
print('T %.2fG jit %.2fG | execs T %.2fG jit %.2fG'%(T/1e9,j/1e9,T2/1e9,j2/1e9))
for f,v in d.most_common(int(sys.argv[3])): print('%5.2f%% %8.1fM insn %8.2fM calls  %s'%(100*v/T,v/1e6,en[f]/1e6,f))
