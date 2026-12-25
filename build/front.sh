#!/bin/bash
# front.sh QEMU-SOURCE: the Choices window (!QEMU.Front), with the crossdev toolchain
cd "$1/ui/riscos-front" && arm-riscos-gnueabihf-gcc -O2 -Wall -static -o Front.elf front.c machine.c && arm-riscos-gnueabihf-strip -o Front,e1f Front.elf
