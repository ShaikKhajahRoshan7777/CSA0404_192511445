# Task 2: Type of Operating System for Each Environment

| Environment | Chosen type | Rejected alternatives and reasons |
|---|---|---|
| Train control | Hard real-time, embedded | Desktop, soft real-time: no guaranteed deadline. |
| Platform display | Embedded (soft real-time not essential) | Desktop: large and needs maintenance. |
| Ticket kiosk | Embedded, hardened | Desktop: large attack surface. Mainframe: unsuitable for a terminal. |
| Staff handheld | Handheld (mobile) | Desktop: poor power management. |
| Control room | Clustered server OS | Single mainframe: single site of failure and high cost. Hard RTOS: limited server software. |
| CCTV analytics | Multiprocessor (SMP), may scale as a cluster | Single processor: too slow. AMP: master becomes a bottleneck. |
| Inter-line link | Distributed system through secure gateways | Direct shared disks: couples failures and trust between operators. |

## Symmetric versus Asymmetric Multiprocessing

In SMP every processor runs the same kernel and takes work from shared or balanced queues. In AMP one master assigns work to the others. Camera streams are independent and alike, so SMP (with GPU accelerators for video inference) balances load better and has no master to fail. AMP suits fixed, dedicated roles.

## Clustered Control-Room Server with Fail-over

Two or three servers exchange heartbeats. State is replicated synchronously, a quorum or witness prevents split-brain, and fencing isolates the failed node before a standby takes over the service address. The target is fail-over within a few seconds.

## Alternative Concept and Complexity Analysis

A mainframe-class machine offers excellent internal redundancy and throughput, but a site, power or software fault can still stop everything, and upfront cost is high. A cluster costs more to administer but uses commodity hardware. As an idealised calculation, one server at 99.9% availability is down about 8.8 hours a year; two independent such servers would give 99.9999%, about 32 seconds. Real results are lower because of shared faults and fail-over time. Throughput does not grow linearly with processors: by Amdahl’s law speed-up is 1 / (s + (1−s)/p); with a 10% serial part, 8 processors give 4.7 times. Full replication needs O(k × m) memory for k nodes holding m data, against O(m) on one machine.

## Evaluation and Verdict

Choose the cluster: availability matters more than the simplicity of one large machine.
