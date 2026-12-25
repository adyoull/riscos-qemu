#!/bin/bash
# bis.sh SEED BLOCK: the first instruction after which the two differ (first pass)
cd /work/x87f; cp f$1.asm full$1.asm; L=$(grep -n "^b$2:" f$1.asm | cut -d: -f1); n=$(awk "NR>$L&&/call done/{print NR-$L-3;exit}" f$1.asm)
C=${4:-1}; for k in $(seq ${3:-1} $n); do awk -v C=$C -v l=$((L+k)) '{print} NR==l{print " pushfd\n cmp dword [cnt]," C "\n jne zz\n call done\nzz: popfd"}' full$1.asm > f999.asm; r=$(bash dump.sh 999 $2); [ -n "$r" ] && { echo "after: $(sed -n $((L+k))p full$1.asm)"; echo "$r"; exit; }; done; echo none
