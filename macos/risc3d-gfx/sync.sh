#!/bin/sh
# SPDX-License-Identifier: MIT
# sync.sh QEMU: gives QEMU (its source) the two files that both sides have, and the made ones
set -e
cd "$(dirname "$0")"; D=$1/hw/display/d3d
python3 gltable.py /usr/include/GL/gl.h /usr/include/GL/glext.h gl-gen.h "$D/mac-gl-gen.c.inc"
cp wire.h "$D/mac-wire.h"; cp gl-gen.h "$D/mac-gl-gen.h"
