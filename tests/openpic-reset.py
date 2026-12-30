# openpic-reset.py QEMU-SYSTEM-PPC: an interrupt that's up at a reset and gone soon after must not stay pending (patch 0091)
import sys,subprocess,socket,json,os,time
B=sys.argv[1]; qs='/tmp/qt.s'; ms='/tmp/qm.s'
def sw(v): return int.from_bytes(v.to_bytes(4,'big'),'little')
def lis(p):
    if os.path.exists(p): os.unlink(p)
    s=socket.socket(socket.AF_UNIX); s.bind(p); s.listen(1); return s
a,b=lis(qs),lis(ms)
p=subprocess.Popen([B,'-L','/work/q-v10.2.0/pc-bios','-M','mac99,via=pmu,audiodev=x','-accel','qtest','-display','none','-audiodev','none,id=x','-nic','none','-qtest','unix:'+qs,'-qmp','unix:'+ms],stderr=None)
t=a.accept()[0].makefile('rw'); m=b.accept()[0].makefile('rw')
def T(x):
    t.write(x+'\n'); t.flush()
    while 1:
        l=t.readline().strip()
        if l.startswith(('OK','FAIL')): return l
def Q(x,**k):
    m.write(json.dumps({'execute':x,'arguments':k})+'\n'); m.flush()
    while 1:
        r=json.loads(m.readline())
        if 'return' in r or 'error' in r: return r
m.readline(); Q('qmp_capabilities')
def find(path='/machine/unattached'):
    for o in Q('qom-list',path=path)['return']:
        if 'openpic' in o['type']: return path+'/'+o['name']
pic=find() or find('/machine') or find('/machine/unattached')
def walk(p,d=0):
    if d>5: return
    for o in Q('qom-list',path=p).get('return',[]):
        if o['type'].startswith('child<'):
            if 'openpic' in o['type']: return p+'/'+o['name']
            r=walk(p+'/'+o['name'],d+1)
            if r: return r
pic=walk('/machine'); print(pic)
def cfg(reg,v,w='writel'): T(f'writel 0xf2800000 0x{sw((1<<12)|reg):x}'); T(f'writel 0x{0xf2c00000+(reg&7):x} 0x{sw(v):x}')
def remap(): cfg(0x10,0x80000000); cfg(4,6)
R=0x80050000+28*0x20
def case(name,up,before,want):
    Q('system_reset'); time.sleep(.3)
    T(f'set_irq_in {pic} unnamed-gpio-in 28 0'); 
    if up: print(' ',T(f'set_irq_in {pic} unnamed-gpio-in 28 1'))
    if up: Q('system_reset'); time.sleep(.3)
    remap()
    if before: T(f'set_irq_in {pic} unnamed-gpio-in 28 0')
    T(f'writel 0x{R:x} 0x{sw(0x0042000d):x}'); T(f'writel 0x{R+16:x} 0x{sw(1):x}')
    v=sw(int(T(f'readl 0x{R:x}').split()[1],16)); act=bool(v&0x40000000)
    print(name,hex(v),'pending' if act else 'quiet','right' if act==want else 'WRONG')
case('nothing raised',0,0,False); case('raised, reset, still raised',1,0,True); case('raised, reset, dropped, then set to level',1,1,False)
p.kill()
