# Task 11: Recommended Operating-System Plan

| Environment | Type and structure | Services and protection | I/O |
|---|---|---|---|
| Train unit | Certified hard RTOS, microkernel | Minimal; secure boot, memory isolation, watchdog | Interrupt, DMA |
| Control room | Clustered Linux, modular | Full server services; roles, audit, encryption | DMA |
| CCTV | SMP Linux, modular | Access control for footage | DMA, accelerators |
| Kiosk | Embedded Linux, modular, minimal | Sandboxing, PCI DSS reader, signed updates | Interrupt |
| Handheld | Managed Android | Device encryption, remote wipe, power saving | Interrupt |
| Display | Embedded Linux, read-only image | Signed messages, watchdog | Interrupt, DMA |
| Inter-line link | Redundant secure gateways | Mutual TLS, firewall, logging | DMA |

## Limitations and Risks

- Several platforms need more skills; use common identity, logging and update tooling.

- RTOS certification is costly and depends on the whole system, not only the kernel.

- Cluster software or configuration faults can affect all nodes; test fail-over regularly.

- Android vendor support may end; specify a support period in procurement.

- The measurements here do not test hard real-time behaviour; the supplier must give worst-case timing evidence.

## Suitability for Five Lines

Trains, displays and kiosks scale by replication. A five-line network should give each line its own control cluster, so a fault stays local, with a distributed, replicated passenger-record service shared between lines. Using the same 4 Mbit/s assumption, 2,400 cameras in the three-line stage already produce about 104 TB a day, so CCTV needs edge processing, several nodes and a retention limit.

## Alternative Concept and Complexity Analysis

One RTOS family on all embedded devices lowers training and administration: update work for 130 trains is still O(n) deployments but from fewer images. The smallest device could use an image of tens of kilobytes to a few megabytes (indicative), though kiosks and displays would need extra graphics, networking and payment software that an RTOS may not offer easily. A common faulty update is a common-mode failure that could affect the whole network. Staged roll-out, signed images and A/B rollback are essential.

## Evaluation and Verdict

The mixed plan is preferred: it matches each OS to its requirement and limits common-mode failure.
