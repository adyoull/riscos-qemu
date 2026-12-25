#!/bin/bash
# mk.sh DIR TARGET.. : quiet build
export PATH=/opt/rcd/riscos-crossdev-toolchain-1.18-x86_64-linux/bin:$PATH; cd /work/$1; shift
ninja "$@" > mk.log 2>&1; r=$?; [ $r = 0 ] || grep -E "error:|undefined ref|FAILED" -A3 mk.log | head -40; echo "build rc $r"
