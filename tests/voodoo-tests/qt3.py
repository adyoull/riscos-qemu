# qt3.py SEED: like qt2.py, over three pictures, each read back and shown
import sys; sys.path.insert(0,"/work/w")
from qt import *
from PIL import Image,ImageChops
import numpy as np
SEED=int(sys.argv[1]); KIND=sys.argv[2] if len(sys.argv)>2 else 'all'; SAVE=len(sys.argv)>3
def scene(c,R_):
    rnd=random.Random(SEED); setup(c); c.w(R['c1'],0x204060); c.w(R['za'],0xffff); c.w(R['fbz'],1<<9|1<<10|1<<14); c.w(R['fill'],0)
    # textures: format 0 (332), 10, 11, 12, 5 (palette), 3, 2; smooth pictures
    fmts=[10,11,12,5,3,2,0]
    for i in range(256):
        g=i; c.w(0x334+(i&1)*4+((i>>1)&3)*8 if 0 else 0x324+16+(i&1)*4, 0x80000000|((i>>1)<<24)|((g)<<16)|((255-g)<<8)|(g*3&255)) if 0 else None
    texs=[]
    for t in range(4 if KIND!='flat' else 0):
        f=rnd.choice(fmts); asp=rnd.choice([0,0,1,2]); wide=rnd.randint(0,1); lod0=rnd.choice([1,2,3]); base=(t*0x40000)>>3
        tl=lod0<<2|lod0<<8|wide<<20|asp<<21
        tm=f<<8; c.w(R['tm'],tm); c.w(R['tlod'],tl); c.w(R['tbase'],base)
        wm=255>>(0 if wide else asp); hm=255>>(asp if wide else 0); W=(wm>>lod0)+1; H=(hm>>lod0)+1
        if f==5:
            for i in range(256): c.w(0x340+(i&7)*4 if 0 else 0x334+((i&1)*4)-0, 0x80000000|((i>>1)<<24)|(i<<16)|((255-i)<<8)|(i*2&255))
        a,b,p=rnd.random()*4,rnd.random()*4,rnd.random()*6
        def px(x,y):
            r=int(127+127*np.sin(a*x*6.3/W+p)); g=int(127+127*np.sin(b*y*6.3/H)); u=int(127+127*np.sin((x/W+y/H)*6.3)); al=int(127+127*np.cos((x/W-y/H)*6.3))
            if f==10: return r>>3<<11|g>>2<<5|u>>3
            if f==11: return (al>>7)<<15|r>>3<<10|g>>3<<5|u>>3
            if f==12: return al>>4<<12|r>>4<<8|g>>4<<4|u>>4
            if f==0: return r>>5<<5|g>>5<<2|u>>6
            return r
        for y in range(H):
            for x in range(0,W,2 if f>=8 else 4):
                if f>=8: d=px(x,y)|px(x+1,y)<<16; o=x//2
                else: d=px(x,y)|px(x+1,y)<<8|px(x+2,y)<<16|px(x+3,y)<<24; o=x//2
                c.w(0x800000|lod0<<17|y<<9|(o<<2 if f>=8 else (x//2)<<2),d)
        texs.append((f,tl,base,wm+1,hm+1))
    for i in range(64):  # fog table: rising
        pass
    fb=[min(255,int(i*4)) for i in range(64)]
    for i in range(32): c.w(R['fogtab']+i*4, fb[2*i]<<8|(min(255,(fb[2*i+1]-fb[2*i])*4))|fb[2*i+1]<<24|((fb[min(63,2*i+2)]-fb[2*i+1])*4)<<16)
    c.w(0x300+0x200-0x300+0x300,0) if 0 else None
    for n in range(14):
        cp=1<<26; al=0; fog=0; fbz=1|1<<9|1<<14; tm=0
        wbuf=rnd.randint(0,1)*0 if KIND in('flat','tex') else SEED&1
        fbz|=wbuf<<3
        if rnd.random()<.8: fbz|=1<<4|3<<5|1<<10
        if KIND!='flat' and rnd.random()<.8:
            f,tl,base,W,H=rnd.choice(texs); cp|=1<<27
            tm=f<<8|1|rnd.choice([0,6])|rnd.choice([0,0xc0]); 
            tm|=1<<12|1<<18|1<<21|1<<27   # decal: zero other, add local
            c.w(R['tm'],tm); c.w(R['tlod'],tl); c.w(R['tbase'],base)
            if KIND=='all': cp|=rnd.choice([1|1<<2, 1|1<<2|1<<10|1<<13|1<<19|1<<22, 1|1<<2|1<<10|1<<13, 1|1<<9|4<<10|1<<13|1<<14, 1|1<<4|1<<9|1<<10|1<<14|1<<2, rnd.getrandbits(26)])
            else: cp|=1|1<<2
        elif KIND=='all' and rnd.random()<.5: cp|=rnd.getrandbits(26)&~3|rnd.choice([0,2])
        if KIND in('all','blend'):
            if rnd.random()<.5: al|=1<<4|rnd.choice([1,2,4,5,6,0])<<8|rnd.choice([0,1,2,4,5,6])<<12
            if rnd.random()<.3: al|=1|rnd.randint(1,7)<<1|rnd.randint(0,255)<<24
            if rnd.random()<.4: fog=1|rnd.choice([0,1<<1,1<<2,1<<5,1<<3,2<<3])
            if rnd.random()<.2: fbz|=1<<1
        if rnd.random()<.3: fbz|=1<<17
        if rnd.random()<.3: c.w(R['clipx'],rnd.randint(0,200)<<16|rnd.randint(300,640)); c.w(R['clipy'],rnd.randint(0,150)<<16|rnd.randint(250,480))
        else: c.w(R['clipx'],640); c.w(R['clipy'],480)
        if cp>>5&3==3: cp&=~0x60
        c.w(R['key'],0x808080); c.w(R['c0'],rnd.getrandbits(32)); c.w(R['c1'],rnd.getrandbits(32)); c.w(R['fogcol'],rnd.getrandbits(24)); c.w(R['za'],0)
        c.w(R['cp'],cp); c.w(R['alpha'],al); c.w(R['fog'],fog); c.w(R['fbz'],fbz)
        if '-v' in sys.argv and not R_: print(n,'cp %x al %x fog %x fbz %x tm %x'%(cp,al,fog,fbz,tm))
        for k in range(2):
            p=[(rnd.uniform(0,640),rnd.uniform(0,480)) for _ in range(3)]
            w=[rnd.uniform(.02,.9) for _ in range(3)] 
            W_,H_=(W,H) if tm else (1,1)
            tri(c,p,[[rnd.randint(0,255) for _ in range(3)] for _ in range(3)],[rnd.randint(0,255) for _ in range(3)],[rnd.randint(0,65535) for _ in range(3)],w,[(rnd.uniform(0,2*W_),rnd.uniform(0,2*H_)) for _ in range(3)])
r=[]
for gl in (0,1):
    c=V(gl)
    for q_ in range(3):
        for k_ in range(4): scene(c,gl)
        b=c.lfb()
        if q_<2: c.w(R['swap'],1)
    c.quit(); r.append(Image.frombytes('RGB',(640,480),b,'raw','BGR;16'))
d=ImageChops.difference(*r); a=np.asarray(d).astype(int).max(axis=2)
print('frames','seed',SEED,KIND,'mean %.2f'%a.mean(),'over 24: %.2f%%'%(100*(a>24).mean()))
if SAVE:
    w=Image.new('RGB',(1920,480)); [w.paste(i,(640*k,0)) for k,i in enumerate(r+[d.point(lambda x:min(255,x*4))])]; w.save('/tmp/c.png')
