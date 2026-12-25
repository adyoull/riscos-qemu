#!/bin/bash
# cmp.sh SEED BLOCKS GEN OLD NEW..: old program against new ones
cd /work/x87f; n=c$1; python3 $3 $1 $2 $4 > $n.asm; nasm -O1 $n.asm -o $n.bin || exit 1
i=0; for B in /tmp/fgl-old /work/bl/qemu-system-i386 /tmp/new-else; do timeout 900 /work/w/trap.sh $B -L ../q-v10.2.0/pc-bios -m 64 -display none -vga none -serial file:$n.$i -device isa-debug-exit,iobase=0xf4 -net none -no-reboot -kernel $n.bin 2>&1 | grep -v ld.so; i=$((i+1)); done
echo "seed $1 $3: $(wc -l <$n.0) blocks; new differs $(paste $n.0 $n.1 | awk '$1!=$2'|wc -l), elsewhere $(paste $n.0 $n.2 | awk '$1!=$2'|wc -l)"
