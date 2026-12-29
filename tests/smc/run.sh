# run.sh SEED ROUNDS [QEMU]: smc.c, needs QEMU's pc-bios beside it as BIOS=...
D=$(cd "$(dirname "$0")" && pwd); cd /tmp
gcc -m32 -O1 -ffreestanding -fno-pic -fno-stack-protector -nostdlib -static -mno-sse -Wl,--build-id=none -Wl,-T,$D/l.ld -DSEED=$1u -DROUNDS=$2 $D/smc.c -o smc$1.elf 2>&1 | grep -i error
echo "seed $1: $(${3:-qemu-system-i386} ${BIOS:+-L $BIOS} -m 64 -display none -vga none -net none -no-reboot -device isa-debug-exit,iobase=0xf4 -serial stdio -kernel smc$1.elf 2>/dev/null | head -c 1500)"
