# Task 12: Day-4 Design Challenge (Driverless Trains and Cloud Ticketing)

## A. Impact Analysis

| Area | Effect of the change |
|---|---|
| OS type | Train computer becomes the driver: hard real-time plus mixed criticality. Cloud adds a distributed system. |
| Services | Radio communication, redundancy, remote diagnostics, identity and consent management. |
| Protection | Authenticated radio messages, partitioning, secure boot, app and API security, tenant isolation. |

## B. Evaluation of the Original Design

| Criterion | Can the original support it? | Gap |
|---|---|---|
| Response time | Partly | Deadlines now cover sensing, driving and radio; radio loss must lead to a safe state. |
| Reliability | Not sufficient | A single train computer is a single point of failure; add redundancy. |
| Security | Not sufficient | Radio and cloud interfaces widen the attack surface. |

## C. Decision: MODIFY

- Redundant train computers running a certified RTOS, with time and space partitioning.

- A hypervisor or separation kernel keeps infotainment and CCTV away from safety functions.

- Dual radio links with authenticated, sequence-numbered messages; on loss of communication the train brakes to a safe stop. Emergency braking stays local and never depends on radio or cloud.

- A standby control site for the cluster.

- Cloud receives pseudonymised analytics; payment and identity data are encrypted and minimised. Compliance with India’s DPDP Act 2023 and data-sharing agreements between line operators must be reviewed.

- Offline ticket validation so a cloud outage does not close the gates.

## D. Evidence-Based Defence and Trade-offs

| Decision | Evidence | Trade-off |
|---|---|---|
| Keep microkernel RTOS | Fault isolation; measured process crossing is microseconds against a 5 ms budget (illustrative only) | Certification effort |
| Partition train functions | Task 8: hardware blocks unprivileged instructions; memory isolation in Task 4 | More integration work |
| Keep interrupts | Task 8: polling could consume the full 5 ms | Careful priority design |
| Keep cluster, add standby site | Task 2 availability analysis | Cost and replication delay |
| Cloud only for non-safety work | Network delay and outages have no hard bound | Extra gateway |

Final decision. The original choices remain sound, so a full redesign is unnecessary. Driverless operation must not start until the supplier proves worst-case timing and safety integrity against the applicable railway standards (for example EN 50128 or EN 50716 for software and EN 50159 for communication).
