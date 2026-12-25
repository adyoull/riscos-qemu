#!/bin/bash
# prof.sh NAME: profile qemu-fgl on the landscape while it draws (PROF_SKIP starts it, quit ends it)
cd /work/vt; N=$1; rm -f /tmp/$N.mon /tmp/$N.prof*
(PROF_SKIP=${K:-12} PROF_OUT=/tmp/$N.prof setsid env "QEMU\$VoodooTimes=1" /work/bu/qemu-arm -plugin /work/w/prof4.so -cpu cortex-a15 -L /opt/armhf ../bl/qemu-fgl -L ../q-v10.2.0/pc-bios -M pc -cpu pentium -m 64 -vga cirrus -accel tcg,tb-size=64 -display none -net none -device voodoo -drive file=vt.img,format=raw,if=ide -monitor unix:/tmp/$N.mon,server,nowait > $N.log 2>&1 &)
s=$SECONDS; until grep -q "has the" $N.log; do sleep .2; done; echo "started at $((SECONDS-s))"; sleep ${S:-9}; echo quit | socat - UNIX-CONNECT:/tmp/$N.mon >/dev/null; sleep 6; grep -v ld.so $N.log
cd /work/bl; for i in /tmp/$N.prof.*; do echo "== $i"; python3 /work/w/profsum.py $i qemu-fgl ${T:-32} 2>/dev/null; done | awk '/==/{h=$0} /total/{if($2>0.05){print h;p=1}else p=0} p'
