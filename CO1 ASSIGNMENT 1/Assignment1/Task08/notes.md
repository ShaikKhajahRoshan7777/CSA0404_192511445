# Task 8: CPU States and Protection

The CPU’s mode bit (privilege level) separates user mode from kernel mode. Instructions that disable interrupts, halt the CPU, change page tables or access devices are privileged. A system call or fault (trap) is raised by the running program; an interrupt comes from hardware. The timer interrupt returns control to the kernel so no program can keep the CPU forever.

If any program could execute cli or hlt on the train unit, a defect could block the hazard interrupt or stop the processor, and the brake would not be applied.

With base and limit registers, every address is checked to lie within base and base + limit; otherwise the hardware traps. Paging does the same page by page with per-process page tables and permission bits.

## Alternative Concept and Complexity Analysis

Polling every 5 ms can notice a hazard almost 5 ms late, using the whole deadline before braking even starts. An interrupt taking about 20 µs leaves about 4.98 ms. Polling costs O(t / T) checks over time t with period T: 200 wake-ups per second even when nothing happens, which prevents deep sleep. If one check took an assumed 1 µs, CPU use is 0.02%; continuous busy-waiting uses 100%.

## Evaluation and Verdict

Use a highest-priority interrupt, a watchdog, and an independent hardware brake path; periodic polling only as a health check.
