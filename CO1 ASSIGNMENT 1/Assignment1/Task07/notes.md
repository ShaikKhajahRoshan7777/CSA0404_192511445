# Task 7: System Programs, Design and Implementation

| System program category | Examples |
|---|---|
| File management | cp, mv, rm |
| Status information | ps, top, df |
| File modification | nano, sed |
| Programming-language support | gcc, make, gdb |
| Program loading | ld.so, linker |
| Communications | ssh, scp, curl |
| Background services | systemd, cron, sshd |

## Policy and Mechanism

Mechanism says how; policy says what. In scheduling, the timer interrupt and context switch are mechanisms, while “the brake task has the highest priority” is policy. In memory protection, page-table permission bits are the mechanism, while “the display program may not read payment pages” is policy.

## Implementation Language

Train OS: C restricted by rules such as MISRA C, with minimal assembly for start-up and context switching, because certified compilers and tools exist. Rust improves memory safety and is attractive, but the qualified toolchain and supplier evidence must be checked. Control room: keep the Linux kernel in C (with limited Rust); write applications in C++, Rust or a managed language.

## Boot Sequence

A loadable kernel module is added with modprobe or insmod: the kernel checks it, links it into kernel space and runs its initialisation function, adding for example a driver without rebooting. lsmod lists modules and rmmod removes them. The train unit should disable run-time loading.

## Check on a Linux Machine

To be completed by the student. This test machine is a lightweight virtual machine without systemd, so systemd-analyze could not run. Run Task07/boot_check.sh on a full Linux installation and add that screenshot here.

## Alternative Concept and Complexity Analysis

An all-assembly kernel might gain speed or size in a few hand-tuned paths, but optimising C compilers are usually competitive. Algorithmic complexity is unchanged: a priority-bitmap scheduler stays O(1) in either language. The source becomes much longer, must be rewritten for each processor, and faults take far more effort to find and certify.

## Evaluation and Verdict

C with a very small assembly layer gives the best balance.
