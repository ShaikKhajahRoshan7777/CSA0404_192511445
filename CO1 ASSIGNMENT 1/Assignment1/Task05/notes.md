# Task 5: System Calls

| Category | Linux examples | Metro use |
|---|---|---|
| Process control | fork, execve, wait, exit | Start control-room jobs |
| File management | openat, read, write, close | Event logs |
| Device management | ioctl, read, write | Sensors, card reader |
| Information maintenance | getpid, clock_gettime | Time-stamps |
| Communication | socket, send, recv, pipe, mmap | Control-room messages |
| Protection | chmod, setuid, umask | Payment data |

## What Happens When a Program Calls read()

On x86-64 the wrapper places the call number in rax and arguments in rdi, rsi and rdx, then executes syscall. The CPU switches to kernel mode and jumps to a fixed entry point. The kernel saves state, validates the descriptor and user buffer, reads from the page cache or starts device I/O (the process may sleep), copies the bytes and returns the count or an error in rax. Parameters may be passed in registers, in a memory block whose address is in a register, or on a stack.

## Completed Program

The output matches the expected result: 5 lines, 69 bytes, 3 calls (64 bytes, 5 bytes, then 0). strace -c reports 5 read() calls because two belong to the dynamic loader reading library headers. With an 8-byte buffer there are 10 calls (9 data calls and end of file); with 4096 bytes there are 2.

## Alternative Concept and Complexity Analysis

With fopen and fgets the C library reads blocks of typically 4096 bytes into its own buffer, so calls are about ⌈n/4096⌉+1 instead of ⌈n/b⌉+1. Both are O(n) in time and in bytes copied, but the constant number of kernel entries is far smaller when 4096 > b. Extra space is O(1): about one 4 KB buffer per stream. For this 69-byte file the traced run of count_stdio used 2 reads on the file, against 3 with the 64-byte buffer.

## Evaluation and Verdict

Use buffered or large-block I/O for logs; use direct read() where each arrival must be handled at once.
