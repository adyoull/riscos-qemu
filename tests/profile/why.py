# classify accesses, weighted: full lookup / near / same, by previous access in the straight-line run
import sys,subprocess,re,collections
N=sys.argv[1]
nn=open(N+'.jit.n','rb').read(); m=open(N+'.jit','rb').read()
ex={}
for l in open(N+'.txt.3'):
    if l[0]=='J':
        a,v=l[1:].split();ex[int(a,16)]=int(v)//nn[(int(a,16)-0x20000000)//4]
R=[(int(p[0],16),int(p[1],16),p[2]) for p in (l.split() for l in open(N+'.map')) if len(p)==3 and p[2].startswith('guest-')]
open('/tmp/a.bin','wb').write(m)
import struct
W=struct.unpack('<%dI'%(len(m)//4),m)
# TB runs: consecutive map entries
T=collections.Counter(); prevend=0; n=0; cur=0; first=True
full=nr=sm=0; pos=collections.Counter()
def isfull(w): return (w&0xfffff0f0)==0xe14600d0 and False
last=None
for a,s,g in R:
    if a!=prevend: k=0       # new TB (gap: exits)
    prevend=a+s
    i=(a-0x20000000)//4; e=i+s//4
    c=0
    for j in range(i,min(e,len(W))):
        q=0x20000000+j*4
        if q in ex: c=ex[q]; cnt=c
        w=W[j]
        if (w>>24)==0x1b:   # blne
            # look back
            b=[W[x] for x in range(max(j-9,i),j)]
            f=any((x&0x0f7000f0)==0x014000d0 and (x>>16&15)==6 for x in b[-9:])
            st = (W[j-1]>>28)==0  # streq before
            kind='st' if st else 'ld'
            cm=W[j-2] if st else W[j-1]
            t='same' if (cm&0x0ff0f000)==0x03100000 else 'full' if f else 'near'
            T[kind,t]+=c; pos[t,min(k,6)]+=c; k+=1
tot=sum(T.values()); print('accesses %.2fG'%(tot/1e9))
for x,v in sorted(T.items()): print(x,'%.1f%%'%(100*v/tot))
print('by place in the block:',[(x,round(100*v/tot,1)) for x,v in sorted(pos.items())])
