#!/bin/bash
# runb.sh SEED BLOCKS [BIN]: random memory and branch programs, stock QEMU against ours. A few blocks never end, on either.
cd /home/claude/x87f; B=${3:-/home/claude/bl/qemu-system-i386}
python3 genb.py $1 $2 > g$1.asm && nasm -O1 g$1.asm -o g$1.bin 2>&1 | head -5
A="-m 64 -display none -vga none -device isa-debug-exit,iobase=0xf4 -net none -no-reboot -kernel g$1.bin"
timeout 12 qemu-system-i386 $A -serial file:s$1.0 >/dev/null 2>&1 & timeout ${L:-45} /home/claude/w/trap.sh $B -L ../q-v10.2.0/pc-bios $A -serial file:s$1.1 > /dev/null 2>&1 & wait
n=$(wc -l < s$1.0) m=$(wc -l < s$1.1)
D=$(paste s$1.0 s$1.1 | awk '$1!=$2' | wc -l); echo "seed $1: $n $m blocks, $D differ"; [ $D = 0 ] && rm g$1.asm g$1.bin s$1.?
