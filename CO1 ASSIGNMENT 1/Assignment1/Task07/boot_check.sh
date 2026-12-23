#!/bin/sh
# Run on a real Linux machine (or a VM), then save the screenshot.
uname -a
sudo dmesg | head -20
systemd-analyze
systemd-analyze blame | head -10
ps -p 1 -o pid,comm
lsmod | head -5
