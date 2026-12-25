; Boot-sector self test and speed test: 32-bit protected mode, answers on COM1.
bits 16
org 0x7c00
 cli
 xor ax,ax
 mov ds,ax
 mov es,ax
 mov bx,0x7e00
 mov ax,0x0201
 mov cx,2
 mov dh,0
 int 0x13
 cli
 xor ax,ax
 mov ss,ax
 mov sp,0x7c00
 in al,0x92
 or al,2
 and al,0xfe
 out 0x92,al
 lgdt [gd]
 mov eax,cr0
 or al,1
 mov cr0,eax
 jmp 8:pm
bits 32
pm: mov ax,16
 mov ds,ax
 mov es,ax
 mov ss,ax
 mov esp,0x90000
 push dword 0x23
 push dword 0x90000
 push dword 0x3002
 push dword 0x1b
 push dword ring3
 iretd
ring3: mov ax,0x23
 mov ds,ax
 mov es,ax
%macro FP 2
 mov ebx,%1
 mov word [0x8010],%2
 call st
.f: fld qword [0x8020]
 fmul dword [kon1]
 fadd st0,st1
 fdiv dword [kon2]
 fsub qword [kon3]
 fst qword [0x8020]
 fistp dword [0x8030]
 call mix
 jnz .f
 call report
%endmacro
F1: FP 'D',0x27f
F2: FP 'E',0x07f
F3: FP 'X',0x37f
F4: FP 'C',0xe7f
 jmp over
 times 510-($-$$) db 0
 dw 0xaa55
over:
; one row of a matrix times a vector, as compilers do it
 mov ebx,'G'
 mov word [0x8010],0x27f
 call st
 mov esi,kon1
.g: fld dword [esi]
 fmul dword [esi+4]
 fld dword [esi+4]
 fmul dword [esi+12]
 fld dword [esi+16]
 fmul qword [0x8020]
 fxch st2
 faddp st1,st0
 faddp st1,st0
 fst qword [0x8020]
 fistp dword [0x8030]
 call mix
 jnz .g
 call report
; C's conversion to int
 mov ebx,'F'
 mov word [0x8010],0x27f
 call st
.h: fld qword [0x8020]
 fadd dword [kon1]
 fst qword [0x8020]
 fnstcw [0x8012]
 mov ax,[0x8012]
 or ah,12
 mov [0x8014],ax
 fldcw [0x8014]
 fistp qword [0x8030]
 fldcw [0x8012]
 call mix
 jnz .h
 call report
 mov ax,0x604     ; isa-debug-exit
 mov dx,0xf4
 out dx,al
h: hlt
 jmp h
st: call t0
 xor edx,edx
 fninit
 fldcw [0x8010]
 mov ecx,ITER/16
 fld1
 fst qword [0x8020]
 ret
mix: xor edx,[0x8020]
 add edx,[0x8030]
 dec ecx
 ret
t0: rdtsc
 mov [0x8000],eax
 mov [0x8004],edx
 ret
report: ; letter ebx, value edx, then milliseconds (both hex)
 mov esi,edx
 rdtsc
 sub eax,[0x8000]
 sbb edx,[0x8004]
 mov ecx,1000000
 div ecx
 mov edi,eax
 mov al,bl
 call pc
 call hex
 mov al,' '
 call pc
 mov esi,edi
 call hex
 mov al,10
 jmp pc
hex: mov cl,8
.l: rol esi,4
 mov eax,esi
 and al,15
 add al,'0'
 cmp al,'9'
 jbe .k
 add al,7
.k: call pc
 dec cl
 jnz .l
 ret
pc: mov dx,0x3f8
 out dx,al
 ret
align 16
kon1: dd 0.7
kon2: dd 1.3
kon3: dq 0.3
kon4: dd 0.45
gdt: dq 0,0x00cf9a000000ffff,0x00cf92000000ffff,0x00cffa000000ffff,0x00cff2000000ffff
gd: dw 39
 dd gdt
 times 1024-($-$$) db 0
