# fx.sh OUT IMG SNAP SKIP G TS NET EXTRA MACHINE: translated code's indirect jumps and unread stores
cd /work/w; O=$1; cp --sparse=always $2.qcow2 cx-$O.qcow2; rm -f /tmp/fx-$O.*; L=; [ $3 = - ] || L="-loadvm $3"
env FX_OUT=/tmp/fx-$O.txt FX_SKIP=$4 FX_G=$5 PROF_TS=$6 "QEMU\$VoodooQueue=0" ../bu/qemu-arm -B 0x100000000 -plugin ./fx.so -cpu cortex-a15 -L /opt/armhf ../bp/qemu-fgl -perfmap -d in_asm -D /tmp/fx-$O.asm -L ../q-v10.2.0/pc-bios -M ${9:-pc} -cpu pentium -m 64 -vga cirrus -accel tcg,tb-size=64 -drive file=cx-$O.qcow2,format=qcow2 -display none -audiodev none,id=snd -device sb16,audiodev=snd -netdev $7,id=net -device pcnet,netdev=net,romfile= $8 -rtc base=localtime $L > fx-$O.log 2>&1 & P=$!; wait $P
mv /tmp/perf-$P.map /tmp/fx-$O.map; rm -f cx-$O.qcow2; python3 fxa.py $O
