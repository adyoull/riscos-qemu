#!/bin/bash
# build.sh ro|lx|x86 : libslirp 4.7.0 (Ubuntu's, with its security patch, and riscos.patch) as a static library in /opt/slirp-$1
cd "$(dirname "$0")/libslirp-v4.7.0"; T=$1; P=/opt/slirp-$T; O=/tmp/slirp-$T; mkdir -p $O $P/lib/pkgconfig $P/include/slirp
export PATH=/opt/rcd/riscos-crossdev-toolchain-1.18-x86_64-linux/bin:$PATH
case $T in
ro) C=arm-riscos-gnueabihf-; F="-mfpu=vfpv3 -mfloat-abi=hard -fstack-clash-protection -I/opt/gtk/sysroot/riscos-gtk/include/glib-2.0 -I/opt/gtk/sysroot/riscos-gtk/lib/glib-2.0/include";;
lx) C=arm-linux-gnueabihf-; F="-marm -march=armv7-a -mfpu=vfpv3 -mfloat-abi=hard -mno-unaligned-access -I/opt/armhf/usr/include/glib-2.0 -I/opt/armhf/usr/lib/arm-linux-gnueabihf/glib-2.0/include";;
x86) C=; F=$(pkg-config --cflags glib-2.0);;
esac
rm -f $O/*.o
for f in src/*.c; do ${C}gcc -O2 -g -D_GNU_SOURCE -DG_LOG_DOMAIN='"Slirp"' -DBUILDING_LIBSLIRP $F -c $f -o $O/$(basename $f .c).o || exit 1; done
rm -f $P/lib/libslirp.a; ${C}ar rcs $P/lib/libslirp.a $O/*.o; cp src/libslirp.h src/libslirp-version.h $P/include/slirp/
printf 'prefix=%s\nName: slirp\nDescription: User-space network stack\nVersion: 4.7.0\nRequires: glib-2.0\nLibs: -L${prefix}/lib -lslirp\nCflags: -I${prefix}/include/slirp\n' $P > $P/lib/pkgconfig/slirp.pc
echo $P done
