# Task 10: Measure and Compare

| File size (bytes) | b = 8 | b = 64 | b = 4096 |
|---|---|---|---|
| 69 | 10 | 3 | 2 |
| 65,536 | 8,193 | 1,025 | 17 |
| 1,048,576 | 131,073 | 16,385 | 257 |

Counts equal ⌈n/b⌉+1, as predicted. strace -c shows two extra calls made by the loader.

| Test | Expectation | Observed in the run shown |
|---|---|---|
| 1,000,000 getpid system calls | Mostly kernel entry cost | 0.068 s total |
| 1,000,000 function calls | Far cheaper, user mode only | 0.001 s total |
| 1,000 fork + wait | Tens of µs each | 36.7 µs each |
| clock_gettime: vDSO / syscall | vDSO faster | 22.0 ns / 107.6 ns |

The results support the judgement that kernel crossings cost much more than function calls. The user/kernel split of such short runs is coarse, so only the totals should be relied on. Values vary between runs.

## Alternative Concept and Complexity Analysis

A vDSO answer runs in user space with no switch to kernel mode. Current Linux does not provide getpid through the vDSO, so this is hypothetical: its time would be close to a function call plus a memory read, and mode switches would fall from 1,000,000 to about zero. The loop stays O(n). clock_gettime, gettimeofday and time can use the vDSO on x86-64 because the kernel publishes the data in shared read-only memory. read, write, fork and open cannot, because they change protected state or need privileged work.

## Evaluation and Verdict

Batch system calls on busy servers; do not use these virtual-machine figures to certify the train deadline.
