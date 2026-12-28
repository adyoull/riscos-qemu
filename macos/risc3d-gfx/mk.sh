#!/bin/sh
# SPDX-License-Identifier: MIT
# mk.sh OUT: the Mac's files, and a disc image with them (needs
# gcc-powerpc-linux-gnu, python3 and hfsutils)
set -e
cd "$(dirname "$0")"; O=${1:-out}; mkdir -p "$O"; O=$(cd "$O" && pwd)
CC=${CC:-powerpc-linux-gnu-gcc}
F="-O2 -mcpu=750 -G0 -msdata=none -fPIC -fvisibility=hidden -ffreestanding -fno-stack-protector -fno-asynchronous-unwind-tables -fno-jump-tables -mno-altivec -Wall -Wno-unused-parameter -Wno-parentheses -Wno-array-bounds -fno-delete-null-pointer-checks"
one() {     # NAME SOURCE IMPORTS
    $CC $F -c -o "$O/$1.o" "$2"
    $CC $F -DIMPORTS="\"$3\"" -c -o "$O/$1-glue.o" glue.S
    $CC -shared -nostdlib -Wl,-T,link.ld -Wl,-Bsymbolic -Wl,--build-id=none -Wl,-z,noexecstack -Wl,--no-warn-rwx-segments -Wl,-z,notext -o "$O/$1.so" "$O/$1.o" "$O/$1-glue.o" -lgcc
}
one engine engine.c engine.imports
python3 mkpef.py "$O/engine.so" "$O/engine.bin" "RISC3D GFX" shlb tnsl "RISC3DGFX|RAVE"
if [ -f ravetest.c ]; then
    F="$F -DMETHODS"
    one ravetest ravetest.c ravetest.imports
    python3 mkpef.py "$O/ravetest.so" "$O/ravetest.bin" "RaveTest" APPL "R3dT" "RaveTest" app
fi
rm -f "$O/disc.img"; dd if=/dev/zero of="$O/disc.img" bs=1024 count=1440 status=none
hformat -l "RISC3D GFX" "$O/disc.img" > /dev/null
hmount "$O/disc.img" > /dev/null
hcopy -m "$O/engine.bin" ":"
[ ! -f "$O/ravetest.bin" ] || hcopy -m "$O/ravetest.bin" ":"
cat > "$O/ReadMe" <<'X'
RISC3D GFX for Mac OS 9

3D for a Power Mac in QEMU, drawn by the graphics processor of the computer that QEMU runs on. Programs that use QuickDraw 3D RAVE have it.

To install it, drag "RISC3D GFX" onto the System Folder's icon and press OK. It's used by programs that you start after that. To remove it, take it out of the Extensions folder.

RaveTest shows whether it's there, and how fast it is.

X
cat LICENSE >> "$O/ReadMe"
hcopy -t "$O/ReadMe" ":Read Me"
hattrib -t ttro -c ttxt ":Read Me"
hls -l
humount
