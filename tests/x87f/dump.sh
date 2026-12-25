#!/bin/bash
# dump.sh SEED BLOCK [BIN]: x87 state and memory after one block, both ways, where they differ
cd /work/x87f; B=${3:-/work/bl/qemu-system-i386}; nasm -O1 -DDUMP=$2 f$1.asm -o d.bin
for x in 0 1; do rm -f d.$x; env 'QEMU$X87='$x timeout 100 /work/w/trap.sh $B -L ../q-v10.2.0/pc-bios -m 64 -display none -vga none -serial file:d.$x -device isa-debug-exit,iobase=0xf4 -net none -no-reboot -kernel d.bin 2>/dev/null; done
paste d.0 d.1 | awk '{k=NR-1; n=(k<27)?(k<7?"env+"k*4:"st"int((k*4-28)/10)"."(k*4-28)%10):"scr+"(k-27)*4} $1!=$2{print n,$0}'
awk "/^b$2:/{p=1} p&&/call done/{exit} p" f$1.asm > blk; head -c 0 blk
