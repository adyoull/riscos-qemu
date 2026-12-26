# genf.py SEED BLOCKS > f.asm : gen.py's random x87 programs, with their data in pages that go away.
# The page fault's handler looks at the x87 (fnsave) and adds it to a hash. The addresses of the last
# instruction and operand are left out: a fault in the middle of a block may find older ones.
import random,sys,struct
R=random.Random(int(sys.argv[1])); N=int(sys.argv[2])
def d(x): return struct.unpack('<Q',struct.pack('<d',x))[0]
def f(x): return struct.unpack('<I',struct.pack('<f',x))[0]
def rd():
    k=R.randrange(12)
    if k<5: return d(R.uniform(-100,100))
    if k==5: return d(float(R.randrange(-70000,70000)))
    if k==6: return R.choice([0,1<<63,d(1.0),d(-1.0),d(0.5),d(2147483647.0),d(-2147483648.0),d(2147483648.5),d(32767.5),d(-32768.5),d(9e18),d(1e30)])
    if k==7: return R.getrandbits(64)
    if k==8: return R.choice([0x7ff0<<48,0xfff0<<48,0x7ff8<<48,0x7ff4<<48,1,0x000fffffffffffff,0x0010<<48,0x7fefffffffffffff,0x7ff4000000000000,0xfff4000000000001])
    if k==9: return d(R.uniform(-1,1)*2.0**R.randrange(-1000,1000))
    if k==10: return d(struct.unpack('<f',struct.pack('<f',R.uniform(-9,9)))[0])   # a float
    return d((R.getrandbits(24)|1<<24|1)*2.0**R.randrange(-30,10))                   # half way for floats
def rf():
    k=R.randrange(9)
    if k<5: return f(R.uniform(-100,100))
    if k==5: return f(float(R.randrange(-300,300)))
    if k==6: return R.choice([0,1<<31,f(1.0),f(0.5),0x7f800000,0x7fc00000,0x7fa00000,1,0x7fffff,0x800000,0x7f7fffff])
    if k==7: return R.getrandbits(32)
    return f(R.uniform(-1,1)*2.0**R.randrange(-125,125))
def rt():
    k=R.randrange(6)
    if k<3: return (0x3fff+R.randrange(-60,60)|R.getrandbits(1)<<15, R.getrandbits(64)|1<<63)
    if k==3: return (0x3fff+R.randrange(-16000,16000)|R.getrandbits(1)<<15, R.getrandbits(64)|1<<63)
    if k==4: return R.choice([(0,0),(0x8000,0),(0x7fff,1<<63),(0xffff,1<<63),(0x7fff,3<<62),(0,1),(0x3fff,1),(0,1<<63)])
    return (0x3fff+R.randrange(-30,30), (R.getrandbits(24)|1<<23)<<40)
D=[rd() for _ in range(256)]; F=[rf() for _ in range(256)]; T=[rt() for _ in range(64)]
I=[R.getrandbits(32) if R.random()<.5 else R.randrange(-1000,1000)&0xffffffff for _ in range(128)]
o=[]; P=o.append
st=lambda: 'st%d'%(R.randrange(8) if R.random()<.25 else R.randrange(3))
q=lambda: 'qword [dd%d]'%R.randrange(256) if R.random()<.6 else 'qword [scr+%d]'%(8*R.randrange(16))
w=lambda: 'dword [ff%d]'%R.randrange(256) if R.random()<.7 else 'dword [scr+%d]'%(4*R.randrange(32))
i4=lambda: 'dword [ii%d]'%R.randrange(128)
i2=lambda: 'word [ii%d]'%R.randrange(128)
s8=lambda: '[scr+%d]'%R.randrange(0,121,1 if R.random()<.1 else 8)
s4=lambda: '[scr+%d]'%R.randrange(0,121,1 if R.random()<.1 else 4)
CW=[0x27f]*6+[0x07f]*5+[0xe7f]*2+[0xc7f,0x67f,0xa7f,0x47f,0x37f,0x37f,0xf7f,0x17f,0x27e,0x20f]
lab=0
def ins():
    global lab
    if R.random()<.2: P(' and dword [pta+((dd0-$$+0x100000)>>12)*4+%d*4],~1\n invlpg [((dd0-$$+0x100000)>>12)*4096+%d*4096+AL]'%((R.randrange(3),)*2))
    r=R.random()
    ar=R.choice(['fadd','fmul','fsub','fsubr','fdiv','fdivr'])
    if r<.14: P(' %s %s'%(ar,w()))
    elif r<.24: P(' %s %s'%(ar,q()))
    elif r<.27: P(' fi%s %s'%(ar[1:],R.choice([i4,i2])()))
    elif r<.34: P(' %s st0,%s'%(ar,st()))
    elif r<.38: P(' %s %s,st0'%(ar,st()))
    elif r<.44: P(' %sp %s,st0'%(ar,st()))
    elif r<.49: P(' fld '+w())
    elif r<.54: P(' fld '+q())
    elif r<.57: P(' fild '+R.choice([i4,i2])())
    elif r<.575: P(' fild '+q())
    elif r<.585: P(' fld tword [tt%d]'%R.randrange(64))
    elif r<.61: P(' fld '+st())
    elif r<.645: P(' fxch '+st())
    elif r<.66: P(R.choice([' fchs',' fabs',' ftst',' fxam',' fld1',' fldz',' fldpi',' fldl2e',' fldln2']))
    elif r<.68: P(' fsqrt')
    elif r<.69: P(R.choice([' frndint',' fsin',' fcos',' fptan',' fsincos',' fpatan',' fprem',' fprem1',' fscale',' fxtract',' fyl2x',' f2xm1',' fdecstp',' fincstp']))
    elif r<.73: P(' %s dword %s'%(R.choice(['fst','fstp']),s4()))
    elif r<.78: P(' %s qword %s'%(R.choice(['fst','fstp']),s8()))
    elif r<.80: P(' %s dword %s'%(R.choice(['fist','fistp','fisttp']),s4()))
    elif r<.815: P(' %s word %s'%(R.choice(['fist','fistp','fisttp']),s4()))
    elif r<.83: P(' %s qword %s'%(R.choice(['fistp','fisttp']),s8()))
    elif r<.835: P(' fstp tword %s'%s4())
    elif r<.855: P(' %s %s'%(R.choice(['fst','fstp']),st()))
    elif r<.875:
        P(' %s %s'%(R.choice(['fcom','fcomp','fucom','fucomp']),st())); P(' fnstsw ax\n add esi,eax')
    elif r<.885: P(' %s %s\n fnstsw [scr+128]'%(R.choice(['fcom','fcomp']),R.choice([w,q])()))
    elif r<.89: P(R.choice([' fcompp',' fucompp']))
    elif r<.905: P(' %s st0,%s\n lahf\n add esi,eax'%(R.choice(['fcomi','fcomip','fucomi','fucomip']),st()))
    elif r<.91: P(' add esi,ebp\n fcmov%s st0,%s'%(R.choice(['b','e','be','u','nb','ne','nbe','nu']),st()))
    elif r<.915: P(' ffree '+st())
    elif r<.93: # C's (int)x
        P(' fnstcw [cw1]\n mov ax,[cw1]\n or ah,12\n mov [cw2],ax\n fldcw [cw2]\n %s\n fldcw [cw1]'%R.choice([' fistp dword '+s4(),' fistp qword '+s8(),' fistp dword '+s4()+'\n fadd '+w()]))
    elif r<.94: P(' mov word [cw2],%d\n fldcw [cw2]'%R.choice(CW))
    elif r<.943: P(' fnclex')
    elif r<.946: P(' movq mm%d,%s\n paddd mm%d,mm%d\n emms'%(R.randrange(8),q(),R.randrange(8),R.randrange(8)))
    elif r<.948: P(' movd mm%d,esi'%R.randrange(8))
    elif r<.95: P(' fnstenv [env]\n fldenv [env]')
    elif r<.952: P(' fnsave [env]\n frstor [env]')
    elif r<.954: P(' fxsave [env]\n fxrstor [env]')
    elif r<.965:
        lab+=1; my=lab; P(' test esi,%d\n jnz near lk%d'%(1<<R.randrange(6),my)); ins(); ins(); P('lk%d:'%my)
    elif r<.97: lab+=1; P(' jmp lk%d\nlk%d:'%(lab,lab))
    elif r<.975: P(' imul edi,esi,77\n xor edx,edx\n div dword [one]')
    else: P(R.choice([' add esi,edi',' mov edi,[scr+4]',' push esi\n pop edi',' lea esi,[esi+edi*2+3]',' xor edi,esi',' cpuid\n xor eax,eax',' rol esi,5']))
print('''bits 32
%define AL 0x800000
org 0x100000
 dd 0x1badb002,0x10000,-0x1badb002-0x10000
 dd 0x100000,0x100000,0,0,start
start: mov esp,stk
 mov eax,cr4
 or eax,0x600
 mov cr4,eax
 lgdt [gd]
 jmp 8:go
go: mov ax,16
 mov ds,ax
 mov es,ax
 mov ss,ax
 xor eax,eax
.p: lea ebx,[eax+7]
 mov ecx,eax
 shr ecx,10
 mov [pt0+ecx],ebx
 mov [pta+ecx],ebx
 add eax,4096
 cmp eax,0x400000
 jb .p
 mov dword [pd],pt0+7
 mov dword [pd+8],pta+7
 mov eax,pf
 mov [idt+14*8],ax
 mov word [idt+14*8+2],8
 mov word [idt+14*8+4],0x8e00
 shr eax,16
 mov [idt+14*8+6],ax
 lidt [ld]
 mov eax,pd
 mov cr3,eax
 mov eax,cr0
 or eax,0x80010000
 mov cr0,eax
 jmp go2
go2:
%ifdef DUMP
%define pp(x) p %+ x
 jmp pp(DUMP)
%endif''')
for b in range(N):
    P('p%d: fninit\n call clear'%b)
    for _ in range(R.randrange(9)): P(R.choice([' fld '+q(),' fld '+w(),' fld '+q(),' fld '+w(),' fild '+i4(),' fld tword [tt%d]'%R.randrange(64)]))
    P(' mov word [cw2],%d\n fldcw [cw2]'%R.choice(CW))
    if R.random()<.85: P(' fld1\n fdiv dword [three]\n fstp st0')
    P(' mov dword [cnt],%d\nb%d:'%(R.randrange(1,5),b))
    for _ in range(R.randrange(3,30)): ins()
    P(' dec dword [cnt]\n jnz near b%d\n call done'%b)
import re
print(re.sub(r'\[((dd|ff|ii|tt)\d+|scr)','[AL+\\1','\n'.join(o)))
print(''' mov ax,0x604
 mov dx,0xf4
 out dx,al
 hlt
clear: mov edi,scr
 mov ecx,40
 xor eax,eax
 rep stosd
 xor esi,esi
 mov ebp,7
 ret
done: add [scr+132],esi
 fnsave [env]
%ifdef DUMP
 inc dword [bn]
 cmp dword [bn],DUMP+1
 jne .no
 mov ebx,env
 mov ebp,27
.d1: mov edx,[ebx]
 add ebx,4
 call pr32
 dec ebp
 jnz .d1
 mov ebx,scr
 mov ebp,36
.d2: mov edx,[ebx]
 add ebx,4
 call pr32
 dec ebp
 jnz .d2
 mov ax,0x604
 mov dx,0xf4
 out dx,al
.no: ret
bn: dd DUMP
%endif
 xor edx,edx
 mov ebx,env
 mov ecx,27
.a: cmp ecx,24
 ja .c
 cmp ecx,20
 ja .e
.c: imul edx,edx,0x01000193
 xor edx,[ebx]
.e: add ebx,4
 loop .a
 imul edx,edx,0x01000193
 xor edx,[fh]
 imul edx,edx,0x01000193
 xor edx,[fh+4]
 mov ebx,scr
 mov ecx,36
.b: imul edx,edx,0x01000193
 xor edx,[ebx]
 add ebx,4
 loop .b
 mov esi,edx
 mov edi,edx
pr32: mov cl,8
.l: rol edx,4
 mov eax,edx
 and al,15
 add al,'0'
 cmp al,'9'
 jbe .k
 add al,39
.k: push edx
 mov dx,0x3f8
 out dx,al
 pop edx
 dec cl
 jnz .l
 mov al,10
 mov dx,0x3f8
 out dx,al
 xor eax,eax
 ret
pf: pushad
 fnsave [sv]
 inc dword [fh]
 mov edx,[fh+4]
 xor ecx,ecx
.h: cmp ecx,3
 jb .y
 cmp ecx,7
 jb .n
.y: imul edx,edx,0x01000193
 xor edx,[sv+ecx*4]
.n: inc ecx
 cmp ecx,27
 jb .h
 mov eax,cr2
 imul edx,edx,0x01000193
 xor edx,eax
 imul edx,edx,0x01000193
 xor edx,[esp+36]
 mov [fh+4],edx
 frstor [sv]
 mov ebx,eax
 shr ebx,12
 sub ebx,0x800
 or dword [pta+ebx*4],1
 invlpg [eax]
 popad
 add esp,4
 iret
ld: dw 15*8-1
 dd idt
gdt: dq 0,0x00cf9a000000ffff,0x00cf92000000ffff
gd: dw 23
 dd gdt
three: dd 3.0
one: dd 1
cw1: dw 0
cw2: dw 0
cnt: dd 0
align 16''')
for i,v in enumerate(D): print('dd%d: dq 0x%x'%(i,v))
for i,v in enumerate(F): print('ff%d: dd 0x%x'%(i,v))
for i,v in enumerate(I): print('ii%d: dd 0x%x'%(i,v))
for i,(e,m) in enumerate(T): print('tt%d: dq 0x%x\n dw 0x%x'%(i,m,e))
print('align 16\nscr: times 160 db 0\nalign 16\nenv: times 512 db 0\n times 4096 db 0\nstk:\nfh: dd 0,0\nsv: times 128 db 0\nalign 8\nidt: times 15*8 db 0\nalign 4096\npd: times 4096 db 0\npt0: times 4096 db 0\npta: times 4096 db 0')
