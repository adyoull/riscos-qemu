#!/bin/bash
# pvill.sh NAME: profile the PC's side of Populous' village (OpenGL does nothing)
cd /work/w; N=$1; rm -f /tmp/$N.mon /tmp/$N.prof*; cp vv.qcow2 pv.qcow2
(PROF_SKIP=${K:-20} PROF_OUT=/tmp/$N.prof setsid env PROF_TS=${TS:-60} "QEMU\$VoodooTimes=1" ${QA:-/work/bu/qemu-arm -plugin /work/w/prof4.so} -cpu cortex-a15 -L /opt/armhf ../bl/qemu-fgl -L ../q-v10.2.0/pc-bios -M pc -cpu pentium -m 64 -vga cirrus -accel tcg,tb-size=64 -drive file=pv.qcow2,format=qcow2 -display none -audiodev none,id=snd -device sb16,audiodev=snd -netdev hubport,id=net,hubid=0 -device pcnet,netdev=net,romfile= -device voodoo -rtc base=localtime -loadvm vill $XA -monitor unix:/tmp/$N.mon,server,nowait > $N.log 2>&1 &)
sleep ${S:-60}; echo quit | socat - UNIX-CONNECT:/tmp/$N.mon >/dev/null; sleep 8; grep -v ld.so $N.log; ls -la /tmp/$N.prof*
for i in /tmp/$N.prof.*; do python3 profsum.py $i ../bl/qemu-fgl ${T:-45} 2>/dev/null; done | awk '/total/{p=($2>0.3)} p'
