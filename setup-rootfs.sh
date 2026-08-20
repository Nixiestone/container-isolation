#!/bin/bash
set -e

ROOTFS="$(dirname "$0")/rootfs"

echo "Building minimal rootfs at $ROOTFS ..."

mkdir -p "$ROOTFS"/{bin,lib,lib64,etc,proc,sys,dev,usr/bin,usr/lib}

cp /bin/bash "$ROOTFS/bin/"
cp /bin/ls /bin/whoami /bin/cat /bin/echo "$ROOTFS/bin/"

cp /usr/lib/x86_64-linux-gnu/libtinfo.so.6 "$ROOTFS/lib/"
cp /usr/lib/x86_64-linux-gnu/libc.so.6 "$ROOTFS/lib/"
cp /usr/lib/x86_64-linux-gnu/libselinux.so.1 "$ROOTFS/lib/"
cp /usr/lib/x86_64-linux-gnu/libgcc_s.so.1 "$ROOTFS/lib/"
cp /usr/lib/x86_64-linux-gnu/libm.so.6 "$ROOTFS/lib/"
cp /usr/lib/x86_64-linux-gnu/libpcre2-8.so.0 "$ROOTFS/lib/"
cp /lib64/ld-linux-x86-64.so.2 "$ROOTFS/lib64/"

echo "root:x:0:0:root:/:/bin/bash" > "$ROOTFS/etc/passwd"

echo "Done. rootfs built at $ROOTFS"
echo "Enter it with: sudo chroot $ROOTFS /bin/bash"

