; boot sector: loads the rest, 32-bit flat, jumps to C
bits 16
org 0x7c00
  cli
  xor ax,ax
  mov ds,ax
  mov ss,ax
  mov sp,0x7c00
  sti
  mov [drv],dl
  mov si,dap
.l: mov ah,0x42
  mov dl,[drv]
  int 0x13
  jc $
  add word [dap+6],0x800      ; 64 sectors on
  add dword [dap+8],64
  dec byte [n]
  jnz .l
  in al,0x92
  or al,2
  out 0x92,al
  cli
  lgdt [gdtr]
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
  fninit
  jmp 0x10000
drv: db 0
n: db 2
align 4
dap: db 16,0
  dw 64,0,0x1000
  dq 1
gdt: dq 0
  dq 0x00cf9a000000ffff
  dq 0x00cf92000000ffff
gdtr: dw 23
  dd gdt
times 510-($-$$) db 0
dw 0xaa55
