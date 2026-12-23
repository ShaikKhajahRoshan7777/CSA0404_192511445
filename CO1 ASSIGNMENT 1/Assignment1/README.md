# CSA0404 Operating Systems - Assignment 1 (CO1): Smart Metro Rail Network

Name: SHAIK KHAJAH ROSHAN    Register number: 192511445

- Compiler: gcc 13.3.0
- Linux: Ubuntu 24.04.5 LTS (single-CPU virtual machine). Replace with your own versions after running.
- Compile: `gcc -std=c11 -Wall -Wextra -O2 -pthread -D_DEFAULT_SOURCE file.c -o file`
- Run everything: `sudo apt install gcc strace && ./run_all.sh`
- VS Code: open this folder (use the WSL extension on Windows), open a .c file, press Ctrl+Shift+B.

| Task | Programs | Result |
|---|---|---|
| 1, 2, 11, 12 | notes and diagrams | Mixed OS plan; modified for driverless operation |
| 3 | ipc_cost.c | A message round trip costs much more than one system call |
| 4 | isolation.c | A second process cannot change the first one's data |
| 5 | count_lines.c (+8, 4096), count_stdio.c | lines 5, bytes 69, read() calls 3 |
| 6 | jobs.c, zombie.c, spawn_bench.c | Status 0, status 7, signal 9; zombies shown |
| 7 | boot_check.sh | Run on a full Linux system (systemd-analyze pending) |
| 8 | privileged.c (x86-64 only) | cli and hlt blocked in user mode |
| 9 | avg_access.c, sensitivity.c | 110.800 / 4.978 / 2.090 ns |
| 10 | count_bench.c, getpid_loop.c, func_loop.c, fork1000.c, vdso.c | See report tables |

The .txt and .png files in each task folder are real outputs from the environment above (images are rendered from the captured text).
