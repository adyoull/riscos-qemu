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
 push dword 0x23
 push dword 0x90000
 push dword 0x3002
 push dword 0x1b
 push dword ring3
 iretd
ring3: mov ax,0x23
 mov ds,ax
 mov es,ax
; 1 integer
 mov ebx,'I'
 call t0
 mov ecx,ITER
 mov eax,1
 xor edx,edx
.a: imul eax,eax,1103515245
 add eax,12345
 mov esi,eax
 shr esi,7
 xor edx,esi
 dec ecx
 jnz .a
 call report
; 2 memory, aligned
 mov ebx,'M'
 call t0
 mov ecx,ITER
 xor edx,edx
.b: mov esi,ecx
 and esi,0xfffc
 mov eax,[0x100000+esi]
 add eax,ecx
 mov [0x100000+esi],eax
 add edx,eax
 dec ecx
 jnz .b
 call report
; 3 memory, unaligned
 mov ebx,'U'
 call t0
 mov ecx,ITER/16
 xor edx,edx
.c: mov esi,ecx
 and esi,0xfffc
 mov eax,[0x100001+esi]
 add eax,ecx
 mov [0x100003+esi],ax
 add edx,eax
 dec ecx
 jnz .c
 call report
; 4 self-modifying code
 mov ebx,'S'
 call t0
 mov ecx,ITER/16384
 xor edx,edx
.d: mov [.i+1],ecx
.i: mov eax,0
 add edx,eax
 dec ecx
 jnz .d
 call report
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
gdt: dq 0,0x00cf9a000000ffff,0x00cf92000000ffff,0x00cffa000000ffff,0x00cff2000000ffff
gd: dw 39
 dd gdt
 times 510-($-$$) db 0
 dw 0xaa55
