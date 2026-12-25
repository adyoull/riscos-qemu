#!/bin/bash
# pop.sh NAME [args]: boot from the clean disc, start Populous's Direct3D version, level 1 (V=, NET= as vd.sh)
cd /work/w; N=$1; shift; qemu-img create -q -f qcow2 -b ${BASE:-vd-clean.raw} -F raw $N.qcow2; bash vd.sh $N $N.qcow2 qcow2 "$@"; sleep ${BOOT:-45}
bash run95.sh $N '"c:\program files\bullfrog\populous demo\d3dpoptbdemo.exe"'; sleep 25
./mon.sh $N "sendkey ret"; sleep 4;  ./mon.sh $N "sendkey down"; sleep 1; ./mon.sh $N "sendkey ret"; sleep 6; ./mon.sh $N "sendkey ret"
