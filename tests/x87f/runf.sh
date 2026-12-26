#!/bin/bash
# runf.sh SEED BLOCKS [BIN]: programs whose data pages vanish, so x87 instructions fault half way; fast x87 off and on
cd "$(dirname "$0")"; B=${3:-/work/bl/qemu-system-i386}
[ -f g$1.bin ] || { python3 genf.py $1 $2 > g$1.asm && nasm -O1 g$1.asm -o g$1.bin || exit 1; }
for x in 0 1; do env 'QEMU$X87='$x timeout 12 /work/w/trap.sh $B -L ../q-v10.2.0/pc-bios -m 64 -display none -vga none -serial file:h$1.$x -device isa-debug-exit,iobase=0xf4 -net none -no-reboot -kernel g$1.bin 2>&1 | grep -v ld.so & done; wait
echo "seed $1: $(wc -l < h$1.0) $(wc -l < h$1.1) blocks, $(paste h$1.0 h$1.1 | awk '$1!=$2' | wc -l) differ"
