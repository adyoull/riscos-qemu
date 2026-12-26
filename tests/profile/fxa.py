import sys,re,bisect,collections
o=sys.argv[1]; T=J=0; B={}; E={}
for l in open(f'/tmp/fx-{o}.txt'):
    p=l.split()
    if p[0]=='T': T,J=int(p[1]),int(p[2])
    elif p[0]=='B': B[int(p[1],16)]=(int(p[2]),int(p[3]))
    else: E[int(p[1])]=list(map(int,p[2:]))
op={}; at=0; new=0
for l in open(f'/tmp/fx-{o}.asm',errors='replace'):
    if l.startswith('0x'): at=int(l[2:].split(':')[0],16)
    elif l.startswith('OBJD-T:'):
        for x in bytes.fromhex(l[8:].strip()): op[at]=x; at+=1
def kind(p):
    x=op.get(p)
    if x is None: return '?'
    while x in (0x66,0x67,0xf2,0xf3,0x2e,0x3e,0x64,0x65): p+=1; x=op.get(p,0)
    if x in (0xc2,0xc3): return 'return'
    if x==0xff: return {2:'indirect call',4:'indirect jump'}.get(op.get(p+1,0)>>3&7,'ff')
    if x in(0xe8,0xe9): return 'direct call/jump, not chained'
    if x>>4==7 or x in (0x0f,0xeb): return 'jcc etc, not chained'
    return '%02x'%x
m={}
for l in open(f'/tmp/fx-{o}.map'):
    p=l.split()
    if len(p)==3 and p[2].startswith('guest-'): m[int(p[0],16)&0xffffffff]=(int(p[1],16),int(p[2][6:],16))
ad=sorted(m); c=collections.defaultdict(lambda:[0,0]); un=[0,0]; ex={}
for a,(n,ms) in B.items():
    i=bisect.bisect_right(ad,a)-1; b=ad[i] if i>=0 else None
    if b is None or a>=b+m[b][0]: k='shared code'
    else:
        k=kind(m[b][1])
    c[k][0]+=n; c[k][1]+=ms
print(f'{T/1e9:.2f} G instructions, {100*J/T:.0f}% translated; per 1000 instructions: indirect branches, target not the last one')
for k,(n,ms) in sorted(c.items(),key=lambda x:-x[1][1])[:12]: print(f'  {k:18} {1000*n/T:7.2f} {1000*ms/T:7.2f}  ({100*ms/max(n,1):.0f}%)')
N=eval(open('/tmp/envofs.py').read())
print('stores to state, % of all instructions: name stores never-read loads helper-stores helper-loads')
g=collections.defaultdict(lambda:[0]*5)
for of,v in E.items():
    nm=next((n for n,a,s in N if a<=of<a+s),'other')
    for i in range(5): g[nm][i]+=v[i]
for k,v in sorted(g.items(),key=lambda x:-x[1][1])[:14]: print('  %-14s'%k,' '.join('%6.2f'%(100*x/T) for x in v))
