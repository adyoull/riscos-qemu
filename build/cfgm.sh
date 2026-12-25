# QEMU for RISC OS with the desktop window: a mixed program (!MesaLibs)
export TC=/opt/rcd/riscos-crossdev-toolchain-1.18-x86_64-linux; export PATH=$TC/bin:$PATH PKG_CONFIG=/opt/pc.sh
DK=/opt/devkit/riscos-mesa-devkit-20.3.5-34; ST=$(arm-riscos-gnueabihf-gcc -print-file-name=mixed-stubs)
mkdir -p /work/bm && cd /work/bm && /work/q-v10.2.0/configure --cross-prefix=arm-riscos-gnueabihf- --cc=arm-riscos-gnueabihf-gcc --cpu=arm --disable-pie \
 --extra-cflags="-mfpu=vfpv3 -mfloat-abi=hard -fstack-clash-protection -D_GNU_SOURCE -ffile-prefix-map=/work/q-v10.2.0/= -ffile-prefix-map=../q-v10.2.0/= -I$DK/include" \
 --extra-ldflags="-rdynamic -Wl,-rpath-link=$ST -L$DK/lib/shared -Wl,--no-as-needed -lEGL -lOSMesa -lMesaGPU" \
 --target-list=i386-softmmu,arm-softmmu --without-default-features --enable-system --enable-tcg --enable-pixman --enable-fdt=internal --disable-docs --disable-tools --disable-werror --disable-download --disable-rust --disable-install-blobs -Driscos_ui=true --enable-slirp "$@"
