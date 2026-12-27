# srun.sh SEED ROUNDS BIN...: stk.c by each QEMU; the lines should be the same
D=$(cd "$(dirname "$0")" && pwd); S=$1 R=$2; shift 2; cd /tmp
gcc -m32 -O1 -ffreestanding -fno-pic -fno-stack-protector -nostdlib -static -mno-sse -Wl,--build-id=none -Wl,-T,$D/l.ld -DSEED=${S}u -DROUNDS=$R $D/stk.c -o s$S.elf 2>&1 | grep -i error
for b in "$@"; do echo "$S $(timeout 100 $b -L /work/q-v10.2.0/pc-bios -m 64 -display none -vga none -net none -no-reboot -device isa-debug-exit,iobase=0xf4 -serial stdio -kernel s$S.elf 2>/tmp/se)"; done
