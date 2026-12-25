#!/bin/sh
export PKG_CONFIG_LIBDIR=/opt/gtk/sysroot/riscos-gtk/lib/pkgconfig PKG_CONFIG_SYSROOT_DIR=/opt/gtk/sysroot
exec pkg-config --static "$@"
