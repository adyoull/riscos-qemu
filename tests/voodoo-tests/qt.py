# qt.py: poke the card through qtest, in software and in OpenGL, and compare the pictures
import socket,struct,subprocess,sys,os,time,random
B='/work/bx/qemu-system-i386'
class V:
    def __init__(s,gl,trace=None):
        s.p='/tmp/qt%d.sock'%os.getpid(); s.m=s.p+'m'
        l=socket.socket(socket.AF_UNIX); 
        if os.path.exists(s.p): os.unlink(s.p)
        l.bind(s.p); l.listen(1)
        env=dict(os.environ,EGL_PLATFORM='surfaceless')
        s.proc=subprocess.Popen([B,'-L','/work/q-v10.2.0/pc-bios','-M','pc','-accel','qtest','-qtest','unix:'+s.p,'-qtest-log','none','-display','none','-vga','cirrus','-net','none','-device','voodoo,addr=5,gl=%s'%('on' if gl else 'off'),'-monitor','unix:%s,server,nowait'%s.m],env=env,stderr=subprocess.PIPE if 0 else None)
        s.s,_=l.accept(); s.f=s.s.makefile('rw'); s.q=[]
        # PCI: BAR0 at 0xf0000000, memory on
        s.cfg(0x10,0xf0000000); s.cfg(4,2); s.cfg(0x40,1)
    def cmd(s,c): s.f.write(c+'\n'); s.f.flush(); 
    def ans(s):
        while 1:
            l=s.f.readline()
            if l.startswith(('OK','FAIL')): return l
    def do(s,c): s.cmd(c); return s.ans()
    def cfg(s,r,v): s.do('outl 0xcf8 0x%x'%(0x80000000|5<<11|r)); s.do('outl 0xcfc 0x%x'%v)
    def w(s,o,v):
        s.f.write('writel 0x%x 0x%x\n'%(0xf0000000+o,v&0xffffffff)); s.q.append(1)
        if len(s.q)>200: s.sync()
    def fl(s,o,v): s.w(o,struct.unpack('I',struct.pack('f',v))[0])
    def sync(s):
        s.f.flush()
        for _ in s.q: s.ans()
        s.q=[]
    def r(s,o): s.sync(); return int(s.do('readl 0x%x'%(0xf0000000+o)).split()[1],16)
    def lfb(s,w=640,h=480):
        # the back buffer, as the PC would read it
        s.sync(); out=b''
        for y in range(h):
            l=s.do('read 0x%x 0x%x'%(0xf0400000+y*2048,w*2)); out+=bytes.fromhex(l.split()[1][2:])
        return out
    def quit(s): s.sync(); s.s.close(); s.proc.kill(); s.proc.wait()
R=dict(vAx=0x08,vAy=0x0c,vBx=0x10,vBy=0x14,vCx=0x18,vCy=0x1c,startR=0x20,startG=0x24,startB=0x28,startZ=0x2c,startA=0x30,startS=0x34,startT=0x38,startW=0x3c,
 dRdX=0x40,dGdX=0x44,dBdX=0x48,dZdX=0x4c,dAdX=0x50,dSdX=0x54,dTdX=0x58,dWdX=0x5c,dRdY=0x60,dGdY=0x64,dBdY=0x68,dZdY=0x6c,dAdY=0x70,dSdY=0x74,dTdY=0x78,dWdY=0x7c,tri=0x80,
 cp=0x104,fog=0x108,alpha=0x10c,fbz=0x110,lfb=0x114,clipx=0x118,clipy=0x11c,nop=0x120,fill=0x124,swap=0x128,fogcol=0x12c,za=0x130,key=0x134,range=0x138,stip=0x140,c0=0x144,c1=0x148,
 fogtab=0x160,init4=0x200,init0=0x210,init1=0x214,init2=0x218,init3=0x21c,vdim=0x20c,bp=0x208,hs=0x220,vs=0x224,tm=0x300,tlod=0x304,tdet=0x308,tbase=0x30c)
def setup(c):
    c.w(R['init1'],(10<<4)|0x1|(1<<8)); c.w(R['init2'],(150<<11)); c.w(R['init3'],(479<<22)); c.w(R['init0'],1)
    c.w(R['bp'],0); c.w(R['vdim'],479<<16|639); c.w(R['hs'],0x2ff0060); c.w(R['vs'],0x1f00010)
    c.w(R['clipx'],640); c.w(R['clipy'],480); c.w(R['lfb'],1<<4|1<<6); c.cfg(0xc0,0)
def plane(p,vals):
    (x0,y0),(x1,y1),(x2,y2)=p; d=(x1-x0)*(y2-y0)-(x2-x0)*(y1-y0)
    dx=((vals[1]-vals[0])*(y2-y0)-(vals[2]-vals[0])*(y1-y0))/d; dy=((x1-x0)*(vals[2]-vals[0])-(x2-x0)*(vals[1]-vals[0]))/d
    return vals[0],dx,dy
def tri(c,p,rgb,a,z,w,st):
    # p: x,y ; rgb: 3 lists; z 0..65535; w 1/w ; st texel coords (times w)
    d=(p[1][0]-p[0][0])*(p[2][1]-p[0][1])-(p[2][0]-p[0][0])*(p[1][1]-p[0][1])
    if abs(d)<4: return
    for n,q in zip('ABC',p): c.w(R['v%sx'%n],int(q[0]*16)); c.w(R['v%sy'%n],int(q[1]*16))
    p=[(int(x*16)/16,int(y*16)/16) for x,y in p]
    def put(n,vals,sc):
        s,dx,dy=plane(p,vals); c.w(R['start'+n],int(s*sc)); c.w(R['d%sdX'%n],int(dx*sc)); c.w(R['d%sdY'%n],int(dy*sc))
    for n,v in zip('RGB',zip(*rgb)): put(n,v,4096)
    put('A',a,4096); put('Z',z,4096); put('W',w,1<<30)
    put('S',[s*q for (s,t),q in zip(st,w)],1<<18); put('T',[t*q for (s,t),q in zip(st,w)],1<<18)
    c.w(R['tri'],0)
