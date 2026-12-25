#!/bin/bash
# vd.sh NAME DISC FMT [args]: Windows with the 3D card, native build (same slots as the Pi's Games)
cd /work/w; N=$1 D=$2 F=$3; shift 3; rm -f /tmp/$N.mon
(EGL_PLATFORM=surfaceless setsid env "QEMU\$VoodooTimes=1" ../bx/qemu-system-i386 -L ../q-v10.2.0/pc-bios -M pc -cpu pentium -m 64 -vga cirrus -accel tcg,tb-size=64 -drive file=$D,format=$F -display none -audiodev none,id=snd -device sb16,audiodev=snd ${NET:--netdev hubport,id=net,hubid=0} -device pcnet,netdev=net,romfile= -device voodoo$V -rtc base=localtime -monitor unix:/tmp/$N.mon,server,nowait "$@" > $N.log 2>&1 &)
