export PATH=/opt/rcd/riscos-crossdev-toolchain-1.18-x86_64-linux/bin:$PATH PKG_CONFIG=/opt/pc.sh
mkdir -p /work/b && cd /work/b && /work/q-v10.2.0/configure --cross-prefix=arm-riscos-gnueabihf- --cc=arm-riscos-gnueabihf-gcc --cpu=arm --static \
 --extra-cflags="-mfpu=vfpv3 -mfloat-abi=hard -fstack-clash-protection -D_GNU_SOURCE" --target-list=${T:-i386-softmmu,arm-softmmu} --without-default-features --enable-system --enable-tcg --enable-pixman --enable-fdt=internal --disable-docs --disable-tools --disable-werror --disable-download --disable-rust --disable-install-blobs "$@"
