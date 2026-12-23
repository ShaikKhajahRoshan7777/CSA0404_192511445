# Task 9: Memory Hierarchy and I/O Systems

| Data | Where to keep it | I/O method |
|---|---|---|
| Timetable | Main memory cache; database on replicated SSD | DMA for storage and network |
| CCTV recordings | SSD buffer, then hard-disk array or network storage | DMA |
| Smart-card transactions | Durable, encrypted, replicated SSD database | Interrupt plus DMA |
| Brake-sensor readings | Registers and locked RAM; event log in non-volatile memory | Interrupt-driven |
| Kiosk and handheld input | RAM | Interrupt-driven |

Programmed I/O keeps the CPU moving every word; interrupt-driven I/O frees it between words but interrupts for each; DMA moves a block and interrupts on completion. DMA suits the CCTV recorder. Assuming 4 Mbit/s per camera, 600 cameras produce 300 MB/s or about 26 TB a day. Caching timetable look-ups in RAM avoids SSD access, which is about a thousand times slower.

## Completed Program

In case A the SSD term is 0.10 × 0.01 × 100,000 = 100 ns of 110.8 ns, about 90%. Raising the cache hit ratio by 1 percentage point saves 10.98 ns; raising the memory hit ratio by 0.1 point saves 9.99 ns. The cache improvement is slightly better in case A, although the two are close.

## Alternative Concept and Complexity Analysis

For 2 GB (2,000,000,000 bytes) in 4-byte words there are 500,000,000 interrupts. At 2 µs each this is 1,000 s, about 16.7 minutes of CPU time. CPU work is O(n/4). With DMA using assumed 1 MB blocks there are 2,000 interrupts, about 4 ms of CPU time: O(n/B). Interrupt I/O needs a device word register and a block buffer; DMA needs pinned buffers, for example two 1 MB buffers so one fills while the other is written. Both use constant buffer space.

## Evaluation and Verdict

DMA is essential for video.
