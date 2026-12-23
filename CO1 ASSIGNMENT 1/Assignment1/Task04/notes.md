# Task 4: Services the Operating System Must Provide

| Service | Train | Control room | CCTV | Kiosk | Handheld | Display |
|---|---|---|---|---|---|---|
| User interface | Minimal status | Yes | Admin only | Touch | Touch | Output only |
| Program execution | Fixed tasks | Yes | Yes | Fixed apps | Apps | Fixed app |
| I/O operations | Yes | Yes | Yes | Yes | Yes | Yes |
| File system | Small log | Yes | Yes | Small, encrypted | Encrypted | Read-mostly |
| Communication | Yes | Yes | Yes | Yes | Yes | Yes |
| Error detection | Essential | Essential | Yes | Yes | Yes | Watchdog |
| Resource allocation | Static priority | Yes | Yes | Limited | Power-aware | Limited |
| Accounting | Event log only | Audit | Usage | Transactions | Usage | Health |
| Protection and security | Essential | Essential | Essential | Essential | Essential | Essential |

The train unit can drop the graphical desktop, general user accounts, swapping, printing, unused network services and dynamic program installation. The control room cannot do without communication, file systems, resource allocation, error detection, accounting and security.

## Protecting Card-Payment Data on a Kiosk

Each program runs as a separate user in its own virtual address space. Page tables prevent one process from addressing another’s memory, and permissions, mandatory access control (SELinux or AppArmor) and restricted debugging close other paths. Card data should be encrypted inside a PCI-certified reader so the main OS never sees the full number.

## Alternative Concept and Complexity Analysis

A full desktop on a kiosk needs gigabytes of RAM and tens of gigabytes of storage, compared with tens to hundreds of megabytes for a reduced embedded Linux (indicative). Start-up rises from a few seconds to tens of seconds or more, and every extra package adds updates: patch work grows O(p) with the number of installed packages p.

## Evaluation and Verdict

Use a minimal signed image with only the services marked above.
