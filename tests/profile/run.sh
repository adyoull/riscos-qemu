#!/bin/bash
# run.sh NAME SECS TS SNAP [extra]: battle under qemu-arm + profile
cd /work/w/g; N=$1 S=$2 TS=$3 SN=$4; shift 4; cp ../bt.qcow2 $N.qcow2; cp /work/bp/qemu-system-i386 $N.elf
timeout -s TERM $S env PROF_TS=$TS PROF_OUT=$PWD/$N.txt $PENV /work/bu/qemu-arm -B 0x100000000 -plugin ../${PLUG:-prof2}.so -cpu cortex-a15 -L /opt/armhf ./$N.elf -L ../../q-v10.2.0/pc-bios -M pc-i440fx-8.2 -cpu pentium -m 64 -vga cirrus -accel tcg,tb-size=64 -drive file=$N.qcow2,format=qcow2 -display none -audiodev none,id=s -device sb16,audiodev=s -netdev user,id=n -device pcnet,netdev=n,romfile= -rtc base=localtime -monitor unix:/tmp/g$N.mon,server,nowait -loadvm $SN "$@" > $N.log 2>&1
echo rc $? >> $N.log
