#!/bin/bash
set -e

REPO_DIR="$(cd "$(dirname "$0")" && pwd)"
ROOTFS="$REPO_DIR/rootfs"

sudo rmdir /sys/fs/cgroup/mycontainer 2>/dev/null || true
sudo mkdir /sys/fs/cgroup/mycontainer
echo "50000 100000" | sudo tee /sys/fs/cgroup/mycontainer/cpu.max > /dev/null
echo "104857600" | sudo tee /sys/fs/cgroup/mycontainer/memory.max > /dev/null

sudo mount -t proc proc "$ROOTFS/proc" 2>/dev/null || true
sudo mount -t sysfs sysfs "$ROOTFS/sys" 2>/dev/null || true
sudo mount --bind /dev "$ROOTFS/dev" 2>/dev/null || true

echo "Launching fully isolated container..."

sudo bash -c '
  echo $$ > /sys/fs/cgroup/mycontainer/cgroup.procs
  exec ip netns exec mycontainer \
    unshare --pid --fork --mount-proc --mount --uts --ipc \
    chroot '"$ROOTFS"' /bin/python3 /app.py
'
