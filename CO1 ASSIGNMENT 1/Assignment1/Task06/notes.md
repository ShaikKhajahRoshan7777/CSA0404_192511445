# Task 6: Process Control System Calls

fork() creates a child copy of the caller; exec() replaces the program in the current process; wait() or waitpid() collects a child’s status; exit() ends a process and records its status. A shell reads a command, forks, the child execs the program, and the parent waits and decodes the status with WIFEXITED and WEXITSTATUS. Separating fork and exec lets the child redirect files, set pipes or drop privileges before the new program starts.

A zombie is a finished child whose parent has not yet waited: it holds only its process-table entry, PID, exit status and usage data. An orphan is a running child whose parent has ended; it is adopted by init or a subreaper, which later reaps it.

## Completed Program

fflush(stdout) empties the library buffer before fork(); otherwise the child could inherit unflushed text and print it a second time, especially when output is redirected to a file or pipe.

## Zombie Demonstration

State Z marks each zombie. The parent removes them by calling waitpid(). If the parent exits first, init adopts and reaps them.

## Alternative Concept and Complexity Analysis

posix_spawn() combines creation and execution and avoids copying the parent’s page tables in typical implementations; fork() uses copy-on-write, so its cost grows with the number of mapped pages, O(pages), while data pages are copied only when written. Threads share one address space, so creation is cheap but isolation is lost: a crash in one command can end the whole shell, and threads cannot each exec a separate program.

## Evaluation and Verdict

Keep fork/exec (or posix_spawn) for commands. Threads are far faster in this test, but they do not run a new program, so the comparison is not like for like.
