import sys,bisect,collections
pf,mp=sys.argv[1:3]; top=int(sys.argv[3])
m={}
for l in open(mp):
    p=l.split()
    if len(p)==3: m[int(p[0],16)]=(int(p[1],16),p[2])
ad=sorted(m); c=collections.Counter(); hb=collections.Counter(); T=0
for l in open(pf):
    a,v=l.split()
    if a[0]!='J': continue
    a=int(a[1:],16); v=int(v); T+=v
    i=bisect.bisect_right(ad,a)-1; b=ad[i]
    if a<b+m[b][0]: c[m[b][1]]+=v; hb[m[b][1]]+=m[b][0]//4
    else: c['slow path/other']+=v
print('jit %.2fG in %d guest insns'%(T/1e9,len(c)))
pg=collections.Counter()
for n,v in c.items(): pg[n[:-3]]+=v
print('pages:',[(n,round(100*v/T,1)) for n,v in pg.most_common(14)])
for n,v in c.most_common(top): print('%5.2f%% %8.1fM len %d %s'%(100*v/T,v/1e6,hb[n],n))
