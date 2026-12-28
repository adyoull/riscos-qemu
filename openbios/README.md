# OpenBIOS

`!QEMU.bios.openbios-ppc` is the Power Mac's firmware: OpenBIOS c3a19c1e (the one QEMU 10.2.0 comes with), with the patch here. It's Mark Cave-Ayland's, from his `screamer` branch, and tells Mac OS that the sound chip is there.

To build it, on Linux with `gcc-powerpc-linux-gnu`, `fcode-utils` and `xsltproc`:

    git clone https://github.com/openbios/openbios && cd openbios
    git checkout c3a19c1e54977a53027d6232050e1e3e39a98a1b
    git apply ../0001-*.patch
    CROSS_COMPILE=powerpc-linux-gnu- ./config/scripts/switch-arch ppc
    make build-verbose

The result is `obj-ppc/openbios-qemu.elf`. OpenBIOS has the GPL, version 2.
