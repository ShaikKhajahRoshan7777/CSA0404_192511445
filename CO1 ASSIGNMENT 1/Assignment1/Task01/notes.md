# Task 1: Requirements of Each Computing Environment

| Environment | Ranked requirements (highest first) | Justification of the ranking |
|---|---|---|
| Train-control unit | 1 Response ≤5 ms; 2 Reliability; 3 Security; 4 Throughput; 5 Battery | A late brake command can cost lives; a correct but late answer is a failure. Data volume is small and power comes from the train. |
| Control-room server | 1 Availability; 2 Data integrity and security; 3 Throughput; 4 Response; 5 Battery | Loss of train positions halts or endangers the line. Records must stay correct. |
| CCTV analytics | 1 Throughput; 2 Reliability; 3 Security (privacy); 4 Response; 5 Battery | 600 streams must be processed continuously; a few seconds of delay is tolerable. |
| Ticket kiosk | 1 Security; 2 Reliability; 3 Response; 4 Throughput; 5 Battery | Card data and cash value make it the main attack target. |
| Staff handheld | 1 Battery (10 h); 2 Security; 3 Reliability; 4 Response; 5 Throughput | A dead device is useless; a lost device must not leak data. |
| Platform display | 1 Reliability; 2 Security; 3 Response; 4 Throughput; 5 Battery | Must run unattended and must never show forged messages. |
| Inter-line data link | 1 Security; 2 Reliability; 3 Response; 4 Throughput; 5 Battery | It crosses organisational boundaries, so authentication and integrity come first. |

## Conflicts and Safety-Critical Requirements

- Guaranteed response conflicts with many background services, updates and paging on the same machine.

- Continuous availability conflicts with urgent security patching; rolling updates on a cluster resolve this.

- Ten-hour battery life conflicts with always-on radios and background synchronisation.

- Strong security (encryption, checks) adds latency; on the train it must be bounded and measured.

- Safety-critical: brake deadline, reliability of the train unit, integrity of train positions and of the radio or data link carrying movement information.

## Lessons from Operating-System History

| Era | Lesson | Applied to |
|---|---|---|
| Batch | Group non-urgent work | Fare reports and video archiving at night |
| Multiprogramming | Keep the CPU busy while I/O waits | CCTV and control room |
| Time-sharing | Fair sharing favours users, not deadlines | Operator consoles; never the brake |
| Personal computers | Friendly interfaces; single-user assumptions | Kiosk screen design only |
| Mobile | Power management and app sandboxing | Handhelds |
| Distributed | Replication removes single failures | Control room, inter-line records |

## Alternative Concept and Complexity Analysis

With one general-purpose desktop OS everywhere, scheduling delay has no guaranteed upper bound: paging, driver activity, updates or antivirus scans may delay the brake task beyond 5 ms, however fast the average is. A real-time OS allows a bound to be analysed. Under an assumed budget of 0.02 ms interrupt latency, 0.1 ms maximum blocking and 0.5 ms brake-task execution, worst-case response is about 0.62 ms. Memory: a desktop OS typically needs gigabytes of RAM and tens of gigabytes of storage (Windows 11 lists 4 GB and 64 GB minimum), against kilobytes to megabytes for an RTOS. Administration looks simpler with one image, but every device then carries unneeded services and patches, and one bad update can hit all of them. With d devices and s services each, patch exposure grows as O(d × s); trimming s reduces it.

## Evaluation and Verdict

The proposal fails the most important requirement of the most critical device, so it is rejected.
