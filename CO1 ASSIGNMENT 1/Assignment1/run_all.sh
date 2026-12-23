#!/bin/bash
# Compiles every program and saves your own outputs to my_outputs.txt in each task folder.
cd "$(dirname "$0")"
for f in Task*/*.c; do gcc -std=c11 -Wall -Wextra -O2 -pthread -D_DEFAULT_SOURCE "$f" -o "${f%.c}" || exit 1; done
run() { d=$1; shift; echo "== $d"; (cd $d && bash -c "$*" 2>&1 | tee my_outputs.txt); }
run Task03 ./ipc_cost
run Task04 ./isolation
run Task05 './count_lines; ./count_lines_8; ./count_lines_4096; strace -c ./count_lines; strace -e trace=read,write,openat ./count_lines'
run Task06 './jobs; ./zombie & P=$!; sleep 1; ps -o pid,ppid,stat,cmd -p $P --ppid $P; wait; ./spawn_bench'
run Task07 ./boot_check.sh
run Task08 ./privileged
run Task09 './avg_access; ./sensitivity'
run Task10 'for s in 69 65536 1048576; do head -c $s /dev/zero > f; for b in 8 64 4096; do ./count_bench f $b; strace -c -e trace=read ./count_bench f $b; done; done; rm f; time ./getpid_loop; time ./func_loop; ./fork1000; ./vdso'
