ENTRY(_start) SECTIONS { . = 0x100000; .text : { *(.mb) *(.text*) *(.rodata*) } .data : { *(.data*) } .bss : { *(.bss*) *(COMMON) } }
