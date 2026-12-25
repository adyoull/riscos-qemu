import sys,subprocess,bisect,collections
pf,elf=sys.argv[1:3]; top=int(sys.argv[3]) if len(sys.argv)>3 else 45
syms=sorted({(int(l.split()[0],16),l.split()[2]) for l in subprocess.check_output(['arm-linux-gnueabihf-nm',elf],text=True).splitlines() if len(l.split())==3 and l.split()[1] in 'tTwW' and '$' not in l})
ad=[s[0] for s in syms]; c=collections.Counter(); T=0
for l in open(pf):
    a,v=l.split(); v=int(v); T+=v
    if a[0]=='J': c['[generated code]']+=v; continue
    if a[0]=='L': c['[lib '+a[1:-3]+'xxx]']+=v; continue
    a=int(a,16)
    if a==0xffffffff:n='[generated code]'
    elif a==0xfffffffe:n='[libs]'
    else:
        i=bisect.bisect_right(ad,a)-1; n=syms[i][1]
    c[n]+=v
print('total %.3f G'%(T/1e9))
for n,v in c.most_common(top): print('%5.2f%% %9.1fM %s'%(100*v/T,v/1e6,n))
