import sys,bisect,collections
pf,mp=sys.argv[1:3]
R=sorted((int(p[0],16),int(p[1],16),p[2]) for p in (l.split() for l in open(mp)) if len(p)==3)
# later maps overwrite; keep last per start
ad=[r[0] for r in R]; c=collections.Counter(); T=0; H=0
for l in open(pf):
    a,v=l.split(); v=int(v); T+=v
    if a[0]!='J': H+=v; continue
    a=int(a[1:],16); i=bisect.bisect_right(ad,a)-1; b=R[i]
    if a<b[0]+b[1]:
        n=b[2]
        if n.startswith('guest-'):
            g=int(n[6:],16); c['%05x'%(g>>16)]+=v
        else: c[n]+=v
    else: c['slow']+=v
print('T',T/1e9,'helpers',H/T)
for n,v in c.most_common(45): print('%5.2f%% %s'%(100*v/T,n))
