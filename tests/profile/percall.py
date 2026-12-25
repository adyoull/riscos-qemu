import subprocess,bisect,collections,sys
n,e=sys.argv[1:3]
syms=sorted({(int(l.split()[0],16),l.split()[2]) for l in subprocess.check_output(['arm-linux-gnueabihf-nm','/work/w/g/%s.elf'%n],text=True).splitlines() if len(l.split())==3 and l.split()[1] in 'tT' and '$' not in l})
ad=[s[0] for s in syms];st=dict(syms)
def load(f):
    d=collections.Counter(); ent=collections.Counter(); T=0
    for l in open(f):
        a,v=l.split(); v=int(v)
        if a[0]=='J': d['JIT']+=v; continue
        if a[0]=='L': continue
        a=int(a,16)
        if a>=0xf0000000: continue
        i=bisect.bisect_right(ad,a)-1; d[syms[i][1]]+=v
        if a in st: ent[st[a]]+=v
    return d,ent
dn,en=load('/work/w/g/%s.txt.3'%n); de,_=load('/work/w/g/%s.txt.3'%e)
# scale: compare entry of JIT blocks? use lookup of exec: scale by helper_load_seg blocks
print('jit blocks per G-insn',dn['JIT'],de['JIT'])
s=(de['JIT']/dn['JIT'])
k=float(sys.argv[3])
r=[(v,f) for f,v in de.items() if f!='JIT']; r.sort(reverse=True)
for v,f in r[:70]: print('%8.1fM insns %8.2fM calls %7.1f each %s'%(v/1e6,en[f]*k/1e6,v/max(1,en[f]*k),f))
print('do_copy calls',en['cirrus_do_copy'], 'frames',en['cirrus_do_copy']/4,'insn/frame M', sum(de.values())/(en['cirrus_do_copy']/4)/1e6)
print('blocks/frame', dn['JIT']/(en['cirrus_do_copy']/4)/1e6)
