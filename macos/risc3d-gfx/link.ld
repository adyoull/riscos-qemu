SECTIONS {
  . = 0;
  .text : { *(.text .text.*) }
  .rodata : { *(.rodata .rodata.*) }
  . = ALIGN(16);
  .imports : { *(.imports) }
  .data : { *(.data .data.*) *(.got2) *(.got) *(.got.plt) *(.sdata*) *(.data.rel*) }
  .bss : { *(.sbss*) *(.bss .bss.*) *(COMMON) }
  .rela.dyn : { *(.rela.*) }
  .dynamic : { *(.dynamic) }
  .dynsym : { *(.dynsym) }
  .dynstr : { *(.dynstr) }
  .hash : { *(.hash) *(.gnu.hash) }
  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) *(.gnu.attributes) }
}
