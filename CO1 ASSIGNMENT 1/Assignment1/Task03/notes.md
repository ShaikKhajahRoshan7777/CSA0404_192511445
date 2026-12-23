# Task 3: Operating-System Structures

| Structure | Reliability | Performance | Ease of updating |
|---|---|---|---|
| Simple / monolithic | Driver fault can crash all | Fast direct calls | Often rebuild and reboot |
| Layered | Easier to verify | Overhead across layers | Clear interfaces |
| Microkernel | Strong fault isolation | Message-passing cost | Restart or replace servers |
| Modular (loadable modules) | Modules share kernel space | Near monolithic | Load and unload at run time |
| Hybrid | Intermediate | Good | Intermediate |

- Linux: monolithic kernel with loadable modules.

- Windows: hybrid kernel (NT).

- Android: modified Linux kernel, hardware abstraction layer, runtime and application framework.

- QNX: microkernel with drivers and file systems as separate processes. FreeRTOS: a small real-time kernel linked with the application; isolation needs memory-protection hardware.

## Defended Choice for Two Environments

Train control: a safety-certified microkernel, because a faulty driver is contained and the trusted code is small. Control room: modular monolithic Linux, because it offers mature clustering, high performance, wide hardware support and live module loading.

## Alternative Concept and Complexity Analysis

A monolithic train kernel serves a request with one system call, O(1) mode entry and exit. A microkernel request needs a message to a server and a reply, still O(1) per request but with a larger constant and more context switches. My measurement below compares a system call with a pipe round trip between two Linux processes. It illustrates the cost of crossing processes; it is not a QNX benchmark, because microkernel IPC is highly optimised. A monolithic kernel holds all drivers in kernel memory, and one bad pointer can stop the whole unit.

## Evaluation and Verdict

Even a round trip of a few microseconds is well below 1% of the 5 ms budget, so isolation is worth its cost.
