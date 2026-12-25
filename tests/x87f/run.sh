#!/bin/bash
# run.sh SEED BLOCKS [BIN]: the same random programs with fast x87 off and on
cd /work/x87f; B=${3:-/work/bl/qemu-system-i386}
[ -f f$1.bin ] || { python3 gen.py $1 $2 > f$1.asm && nasm -O1 f$1.asm -o f$1.bin || exit 1; }
for x in 0 1; do env 'QEMU$X87='$x timeout 600 /work/w/trap.sh $B -L ../q-v10.2.0/pc-bios -m 64 -display none -vga none -serial file:o$1.$x -device isa-debug-exit,iobase=0xf4 -net none -no-reboot -kernel f$1.bin 2>&1 | grep -v ld.so & done; wait
echo "seed $1: $(wc -l < o$1.0) $(wc -l < o$1.1) blocks, $(paste o$1.0 o$1.1 | awk '$1!=$2' | wc -l) differ"
