import struct,subprocess,collections,re,sys
import array
m=open('/tmp/jit.bin','rb').read(); n=open('/tmp/jit.bin.n','rb').read()
W=memoryview(m).cast('I')
c=collections.Counter(); T=0
for l in open('/work/w/g/'+sys.argv[1]+'.txt.3'):
    if l[0]!='J': continue
    a,v=l[1:].split(); i=(int(a,16)-0x20000000)//4; v=int(v); k=n[i]; T+=v
    x=v//k if k else 0
    for w in W[i:i+k]: c[w]+=x
u=list(c); open('/tmp/u.bin','wb').write(struct.pack('<%dI'%len(u),*u))
o=subprocess.run(['arm-linux-gnueabihf-objdump','-D','-b','binary','-marm','/tmp/u.bin'],capture_output=True,text=True).stdout
d={}
for l in o.splitlines():
    p=l.split('\t')
    if len(p)>=3 and re.match(r'\s*[0-9a-f]+:',p[0]): d[int(p[0].strip(' :'),16)//4]=' '.join(p[2:]).split('@')[0].split('\t')[0].strip()
print('total %.2fG unique %d'%(T/1e9,len(u)))
g=collections.Counter()
for i,w in enumerate(u):
    s=d.get(i,'?'); t=re.sub(r'\br([0-9]|1[0-2])\b|\b(ip|sl|fp|r6)\b',lambda q:'env' if q[0]=='r6' else 'rN',s)
    t=re.sub(r'#-?(0x)?[0-9a-f]+','#n',t) if 'env' not in t else t
    t=re.sub(r'\b0x[0-9a-f]+','ADR',t)
    g[t]+=c[w]
for t,v in g.most_common(int(sys.argv[2])): print('%5.2f%% %s'%(100*v/T,t))
