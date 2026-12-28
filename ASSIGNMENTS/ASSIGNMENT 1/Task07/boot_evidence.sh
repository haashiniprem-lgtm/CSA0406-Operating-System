#!/bin/sh
# Run on the student's Linux system; output is not available from this Windows host.
set -u
echo '=== kernel and distribution ==='
uname -a
cat /etc/os-release
echo '=== recent kernel messages ==='
dmesg | head -n 25 || echo 'dmesg unavailable or permission denied'
echo '=== boot timing ==='
systemd-analyze time || echo 'systemd-analyze unavailable on this system'
echo '=== loaded modules ==='
lsmod | head -n 20 || echo 'lsmod unavailable'
