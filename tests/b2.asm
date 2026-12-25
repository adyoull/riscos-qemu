; Boot-sector self test and speed test: 32-bit protected mode, answers on COM1.
bits 16
org 0x7c00
 cli
 xor ax,ax
 mov ds,ax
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
%macro FP 2
 mov ebx,%1
 call t0
 xor edx,edx
 mov word [0x8010],%2
 fninit
 fldcw [0x8010]
 mov ecx,ITER/16
 fld1
 fst qword [0x8020]
.f: fld qword [0x8020]
 fmul dword [kon1]
 fadd st0,st1
 fdiv dword [kon2]
 fsub qword [0x8020]
 fst qword [0x8020]
 fistp dword [0x8030]
 xor edx,[0x8020]
 add edx,[0x8030]
 dec ecx
 jnz .f
 call report
%endmacro
 xor edx,edx
F1: FP 'D',0x27f
F2: FP 'X',0x37f
F3: FP 'C',0xe7f
 mov ax,0x604     ; isa-debug-exit
 mov dx,0xf4
 out dx,al
h: hlt
 jmp h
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
kon1: dd 3.7
kon2: dd 1.3
gdt: dq 0,0x00cf9a000000ffff,0x00cf92000000ffff
gd: dw 23
 dd gdt
 times 510-($-$$) db 0
 dw 0xaa55
