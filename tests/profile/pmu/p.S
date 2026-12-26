 .arm
 .text
 .macro ENTER
 push {r4-r11,lr}
 mov r11,r0
 mrs r9,cpsr
 swi 0x20016            @ XOS_EnterOS
 .endm
 .macro LEAVE
 msr cpsr_c,r9
 pop {r4-r11,pc}
 .endm
 .global pmu_set
pmu_set:
 ENTER
 mov r0,#2             @ SDER.SUNIDEN: count in secure user mode
 mcr p15,0,r0,c1,c1,1
 isb
 mvn r0,#0
 mcr p15,0,r0,c9,c14,2
 mcr p15,0,r0,c9,c12,2  @ all off
 mov r1,#0
1: mcr p15,0,r1,c9,c12,5
 isb
 ldr r2,[r11,r1,lsl#2]
 mcr p15,0,r2,c9,c13,1
 add r1,r1,#1
 cmp r1,#6
 blt 1b
 mvn r0,#0
 mcr p15,0,r0,c9,c12,3  @ overflow flags
 mrc p15,0,r0,c9,c12,0
 orr r0,r0,#0xf         @ on, reset all, cycles by 64
 mcr p15,0,r0,c9,c12,0
 ldr r0,=0x8000003f
 mcr p15,0,r0,c9,c12,1
 isb
 LEAVE
 .global pmu_read
pmu_read:
 ENTER
 mrc p15,0,r0,c9,c13,0
 str r0,[r11]
 mov r1,#0
1: mcr p15,0,r1,c9,c12,5
 isb
 mrc p15,0,r2,c9,c13,2
 add r1,r1,#1
 str r2,[r11,r1,lsl#2]
 cmp r1,#6
 blt 1b
 mrc p15,0,r0,c1,c0,0
 str r0,[r11,#28]
 mrc p15,0,r0,c1,c0,1
 str r0,[r11,#32]
 mrc p15,0,r0,c9,c12,0
 str r0,[r11,#36]
 mrc p15,0,r0,c2,c0,0
 str r0,[r11,#40]
 mrc p15,0,r0,c2,c0,1
 str r0,[r11,#44]
 mrc p15,0,r0,c2,c0,2
 str r0,[r11,#48]
 mrc p15,0,r0,c10,c2,0
 str r0,[r11,#52]
 mrc p15,0,r0,c1,c1,1   @ SDER, in nmrr's place
 str r0,[r11,#56]
 mrc p15,0,r0,c9,c12,3
 str r0,[r11,#60]
 LEAVE
 .global pmu_off
pmu_off:
 ENTER
 mvn r0,#0
 mcr p15,0,r0,c9,c12,2
 mrc p15,0,r0,c9,c12,0
 bic r0,r0,#9
 mcr p15,0,r0,c9,c12,0
 mov r0,#0
 mcr p15,0,r0,c1,c1,1
 LEAVE
 .ltorg
