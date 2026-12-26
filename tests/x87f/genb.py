# genb.py SEED BLOCKS > f.asm : random programs of integer, memory and branch instructions, in pages
# that come, go, move and turn read-only; prints a hash of registers and memory after each block
import random,sys
R=random.Random(int(sys.argv[1])); N=int(sys.argv[2]); o=[]; P=o.append
V=0x400000; NP=16; lab=0; pf=0
r32=['eax','ebx','ecx','edx']; r16=['ax','bx','cx','dx']; r8=['al','bl','cl','dl','ah','bh','ch','dh']
last=None
def ea():
    global last
    k=R.random()
    if last and k<.45:
        b,d=last; d+=R.choice([-8,-4,4,8,1,2,-1,12,64,-128,1000]) if R.random()<.9 else 0
    elif k<.62: b,d='c',R.randrange(16,NP*4096-16)&(~3 if R.random()<.85 else ~0)
    elif k<.72: b,d='c',R.choice([4096*R.randrange(1,NP)+R.randrange(-6,6)])
    else:
        b=R.choice(['esi','edi','ebp','esi','edi','esp']); d=R.randrange(-0x700,0x700)&(~3 if R.random()<.85 else ~0)
        if b=='esp': d&=0xfc
        if R.random()<.12: d=R.choice([0,-4,4,2])
    if b=='c': d=min(max(d,8),NP*4096-16)
    last=(b,d)
    if b=='c': return '[0x%x]'%(V+d)
    if b!='esp' and R.random()<.1: last=None; return '[%s+tix*4+%d]'.replace('tix','eax')%(b,d) if 0 else '[%s%+d]'%(b,d)
    return '[%s%+d]'%(b,d)
cc=['z','nz','c','nc','s','ns','l','ge','le','g','be','a','o','no','p','np']
def ins():
    global lab,last
    r=R.random(); s=R.choice([32,32,32,32,16,8]); rg={32:r32,16:r16,8:r8}[s]; w={32:'dword',16:'word',8:'byte'}[s]
    if r<.27: P(' mov %s,%s'%(R.choice(rg),ea()))
    elif r<.45: P(' mov %s,%s'%(ea(),R.choice(rg)))
    elif r<.50: P(' %s %s,%s'%(R.choice(['add','sub','xor','or','and','cmp','adc','sbb']),R.choice(rg),ea()))
    elif r<.55: P(' %s %s,%s'%(R.choice(['add','sub','xor','or','cmp','adc']),ea(),R.choice(rg)))
    elif r<.58: P(' %s %s %s'%(R.choice(['inc','dec','not','neg']),w,ea()))
    elif r<.61: P(' %s %s,%s'%(R.choice(['movzx','movsx']),R.choice(r32),'%s %s'%(R.choice(['byte','word']),ea())))
    elif r<.64: P(' mov %s %s,%d'%(w,ea(),R.getrandbits(s)))
    elif r<.70: P(' %s %s,%s'%(R.choice(['add','sub','xor','cmp','test']),R.choice(r32),R.choice(r32)))
    elif r<.73: P(' lea %s,[%s+%s*%d+%d]'%(R.choice(r32),R.choice(r32),R.choice(r32),R.choice([1,2,4]),R.randrange(-99,99)))
    elif r<.79:
        lab+=1; me=lab; P(' %s %s,%s\n j%s near lb%d'%(R.choice(['cmp','test','add']),R.choice(r32),R.choice(r32),R.choice(cc),me))
        for _ in range(R.randrange(0,6)): ins()
        P('lb%d:'%me)
    elif r<.80: P(' set%s %s'%(R.choice(cc[:14]),R.choice(r8))) if 0 else P(' cmp %s,%s\n set%s %s'%(R.choice(r32),R.choice(r32),R.choice(cc),R.choice(r8)))
    elif r<.84: a,b=R.choice(r32),R.choice(r32); P(' push %s'%a); [ins2() for _ in range(R.randrange(4))]; P(' pop %s'%b)
    elif r<.87: P(' add %s,%d'%(R.choice(['esi','edi','ebp']),R.choice([4,-4,8,1,-1,16,-16])))
    elif r<.89: P(' mov %s,%s\n and %s,0xffc\n mov %s,[esi+%s]'%(('ecx','edx')*2+('ecx',)) if 0 else ' mov ecx,edx\n and ecx,0xffc\n mov %s,[esi+ecx-0x800]'%R.choice(r32)); last=None
    elif r<.91: P(' xchg %s,%s'%(R.choice(r32),ea()))
    elif r<.93: P(' push dword %s\n pop dword %s'%(ea(),ea())) if last is None or last[0]!='esp' else P(' nop')
    elif r<.945:  # a page changes
        v=R.randrange(NP); k=R.randrange(4)
        if k==0: P(' mov dword [pt+%d],0'%((V>>12)*4+v*4))
        elif k==1: P(' and dword [pt+%d],~2'%((V>>12)*4+v*4))
        else: P(' mov dword [pt+%d],0x%x'%((V>>12)*4+v*4,0x300000+R.randrange(8)*4096+R.choice([3,3,1,0x23,0x63])))
        P(' invlpg [0x%x]'%(V+v*4096))
        if R.random()<.3: P(' mov eax,cr3\n mov cr3,eax')
    elif r<.955: P(' cld\n push ecx\n push esi\n push edi\n mov ecx,%d\n rep movs%s\n pop edi\n pop esi\n pop ecx'%(R.randrange(40),R.choice('bwd')))
    elif r<.97: lab+=1; P(' jmp lb%d\n nop\nlb%d:'%(lab,lab))
    elif r<.98: P(' shl %s,%d'%(R.choice(r32),R.randrange(1,31)))
    else: P(' bswap %s'%R.choice(r32))
def ins2():
    P(' %s %s,%s'%(R.choice(['mov','add','xor']),R.choice(r32),'[esp+%d]'%(4*R.randrange(4)))) if R.random()<.5 else P(' mov [esp+%d],%s'%(4*R.randrange(3),R.choice(r32)))
def setup():
    P(' mov esi,0x%x\n mov edi,0x%x\n mov ebp,0x%x\n mov esp,0x%x'%tuple((V+R.randrange(0x3000,NP*4096-0x3000)&(~3 if R.random()<.93 else ~0)) if i<3 else V+R.randrange(0x3000,NP*4096-0x3000)&~3 for i in range(4)))
print('''bits 32
org 0x100000
 dd 0x1badb002,0x10000,-0x1badb002-0x10000
 dd 0x100000,0x100000,0,0,start
start: mov esp,stk
 lgdt [gd]
 jmp 8:go
go: mov ax,16
 mov ds,ax
 mov es,ax
 mov ss,ax
 mov edi,pt
 mov eax,3
 mov ecx,2048
.p: stosd
 add eax,4096
 loop .p
 mov eax,pfh
 mov [idt+14*8],ax
 shr eax,16
 mov [idt+14*8+6],ax
 mov word [idt+14*8+2],24
 mov word [idt+14*8+4],0x8500
 lidt [id]
 mov ax,0x28
 ltr ax
 mov eax,pd
 mov cr3,eax
 mov eax,cr0
 or eax,0x80010000
 mov cr0,eax''')
for b in range(N):
    P('p%d: mov esp,stk\n call fresh'%b)
    P(' mov dword [cnt],%d'%R.choice([1,2,5,30,60]))
    P(' mov eax,0x%x\n mov ebx,0x%x\n mov ecx,0x%x\n mov edx,0x%x\nb%d:'%(*[R.getrandbits(32) for _ in range(4)],b)); setup(); last=None
    for _ in range(R.randrange(5,45)): ins()
    P(' dec dword [cnt]\n jnz near b%d\n pushfd_ax\n mov esp,stk\n call done'%b)
out='\n'.join(o).replace(' pushfd_ax',' mov [sv],esi\n mov [sv+4],edi\n mov [sv+8],ebp\n mov [sv+12],esp')
print(out)
print(''' mov ax,0x604
 mov dx,0xf4
 out dx,al
 hlt
fresh: mov ecx,%d
 mov eax,0x300003
 mov edi,pt+%d
.a: stosd
 add eax,4096
 cmp eax,0x308000
 jb .b
 sub eax,0x8000
.b: loop .a
 mov eax,cr3
 mov cr3,eax
 mov edi,0x300000
 mov ecx,8192
 mov eax,0x12345678
.c: stosd
 imul eax,eax,0x01000193
 add eax,ecx
 loop .c
 ret
done: mov [sv+16],eax
 mov [sv+20],ebx
 mov [sv+24],ecx
 mov [sv+28],edx
 xor edx,edx
 mov ebx,sv
 mov ecx,9
.a: imul edx,edx,0x01000193
 xor edx,[ebx]
 add ebx,4
 loop .a
 mov ebx,0x300000
 mov ecx,8192
.b: imul edx,edx,0x01000193
 xor edx,[ebx]
 add ebx,4
 loop .b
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
 mov dword [sv+32],0
 ret
; page fault, as a task switch: the interrupted esp may be in a page that's away
pfh_: iret
pfh: mov eax,cr2
 inc dword [sv+32]
 mov ebx,eax
 shr ebx,12
 lea ecx,[pt+ebx*4]
 test dword [ecx],1
 jnz .w
 and ebx,7
 shl ebx,12
 add ebx,0x300003
 mov [ecx],ebx
 jmp .i
.w: or dword [ecx],2
.i: invlpg [eax]
 add esp,4
 iret
 jmp pfh
align 16
gdt: dq 0,0x00cf9a000000ffff,0x00cf92000000ffff
 dw 103,(tss2-$$+0x100000)&0xffff,((tss2-$$+0x100000)>>16)|0x8900,0
 dq 0
 dw 103,(tss1-$$+0x100000)&0xffff,((tss1-$$+0x100000)>>16)|0x8900,0
gd: dw 47
 dd gdt
id: dw 255
 dd idt
cnt: dd 0
sv: times 9 dd 0
align 16
idt: times 256 db 0
align 16
tss1: times 7 dd 0
 dd pd
 times 18 dd 0
tss2: dd 0,0,0,0,0,0,0
 dd pd,pfh,2,0,0,0,0,stk2,0,0,0
 dd 16,8,16,16,16,16,0,0x680000
align 4096
pd: dd pt+3,pt+4096+3
 times 1022 dd 0
pt: times 2048 dd 0
 times 4096 db 0
stk: times 4096 db 0
stk2:'''%(NP,(V>>12)*4))
