#!/bin/bash
# arm.sh NAME [args]: ARM Linux build; keeps the first 640x480 pictures as /tmp/NAME-n.ppm
cd /work/vt; N=$1; shift
(setsid env $E qemu-arm -cpu max -L /opt/armhf ../bl/qemu-system-i386 -L ../q-v10.2.0/pc-bios -M pc -cpu pentium -m 64 -vga cirrus -display none -net none -device voodoo$V -drive file=vt.img,format=raw,if=ide -monitor unix:/tmp/$N.mon,server,nowait "$@" > $N.log 2>&1 &)
for i in $(seq 60); do sleep 1; grep -q "has the" $N.log && break; done; sleep 5
echo "screendump /tmp/$N.ppm" | socat - UNIX-CONNECT:/tmp/$N.mon >/dev/null; sleep 2; echo quit | socat - UNIX-CONNECT:/tmp/$N.mon >/dev/null
python3 -c "
from PIL import Image;Image.open('/tmp/$N.ppm').save('/tmp/c.png')"; tail -3 $N.log
