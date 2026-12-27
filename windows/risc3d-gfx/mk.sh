#!/bin/bash
# mk.sh [-DDEBUG]: build the driver into out/, and out/risc3d-gfx.img, a floppy disc of it
# Needs Open Watcom 2 (WATCOM set, its tools in PATH), MinGW-w64 for i686, Python 3, gcc and mtools.
# -DDEBUG: the DLL says what it's asked to QEMU's -debugcon.
set -e
cd "$(dirname "$0")"; HERE=$PWD; rm -rf out; mkdir -p out/o; cd out/o
V=$HERE/vmdisp9x; export INCLUDE=$WATCOM/h/win:$WATCOM/h
I="-I$WATCOM/h/win -I$V/ddk -I$V/vmware -I$V -I$HERE -I$WATCOM/h -DDRV_VER_BUILD=130"
gcc -O -w $V/fixlink/fixlink.c -o fixlink
for f in dibcall drvlib enable init pm16_calls_qemu palette modes scrsw; do wcc -q -wx -s -zu -zls -wcd=303 -4 -fp3 -zW $I -fo=$f.obj $V/$f.c; done
wcc -q -wx -s -zu -zls -wcd=303 -4 -fp3 -zW $I -fo=rgfx16.obj $HERE/rgfx16.c
for f in dibthunk sswhook; do wasm -q -fo=$f.obj $V/$f.asm; done
for f in vxd_main_qemu vxd_fbhda vxd_fbhda_dd vxd_lib vxd_vbe_qemu vxd_vdd_qemu vxd_mouse vxd_wram vxd_async vxd_terror vmware/pci; do
    wcc386 -q -wx -s -zls -mf -DVXD32 -fpi87 -ei -oeatxhn -wcd=303 -4s -fp3 -d0 $I -fo=$(basename $f).obj $V/$f.c; done
for f in colortab config fonts fonts120; do
    wcc -q $I -fo=$f.obj $V/res/$f.c; wlink op quiet disable 1014,1023 name $f.bin sys dos output raw file $f.obj; done
wlib -b -q -n -fo -ii @$V/ddk/dibeng.lbc dibeng.lib
wrc -q -r -ad -bt=windows -fo=rgfx.res -I. -I$V -I$V/res -I$WATCOM/h/win -DDRV_VER_BUILD=130 $V/res/rgfx.rc
wlink op quiet, start=DriverInit_ disable 2055 $(printf 'file %s ' dibcall.obj dibthunk.obj drvlib.obj enable.obj init.obj rgfx16.obj pm16_calls_qemu.obj palette.obj sswhook.obj modes.obj scrsw.obj) @$HERE/drv.lnk
wrc -q rgfx.res rgfx.drv; ./fixlink -40 rgfx.drv
wlink op quiet $(printf 'file %s ' vxd_main_qemu.obj pci.obj vxd_fbhda.obj vxd_fbhda_dd.obj vxd_lib.obj vxd_vbe_qemu.obj vxd_vdd_qemu.obj vxd_mouse.obj vxd_wram.obj vxd_async.obj vxd_terror.obj) @$HERE/vxd.lnk
./fixlink -vxd32 rgfx.vxd
C="i686-w64-mingw32-gcc -march=pentium -mno-mmx -ffreestanding -fno-stack-protector -fno-ident -nostdlib -s -Wall"
$C -O2 $1 -shared -Wl,--image-base,0xB00B0000,--disable-dynamicbase,--disable-nxcompat,--enable-stdcall-fixup,-e,_DllMain@12,--subsystem,windows:4.0 -o rgfx32.dll $HERE/rgfx32.c $HERE/rgfx32.def -lkernel32 -luser32
python3 $HERE/share.py rgfx32.dll
mv rgfx.drv rgfx.vxd rgfx32.dll ..; cd ..
for f in lock squares; do $C -w -Os -mwindows -Wl,-e,_start,--subsystem,windows:4.0 -o $f.exe $HERE/tests/$f.c -lkernel32 -luser32 -lgdi32 -ldxguid; done
cp $HERE/rgfx.inf .; { cat $HERE/README.txt; echo; echo; cat $V/LICENSE; } | sed 's/\r*$/\r/' > licence.txt
dd if=/dev/zero of=risc3d-gfx.img bs=1024 count=1440 status=none; mformat -i risc3d-gfx.img -f 1440 -v RISC3DGFX ::
mcopy -i risc3d-gfx.img rgfx.drv rgfx.vxd rgfx32.dll rgfx.inf licence.txt ::
rm -rf o; ls -la
