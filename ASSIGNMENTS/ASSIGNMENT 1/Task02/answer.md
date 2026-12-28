# Task 2 - Judge the type of operating system for each environment

| Environment | Recommended OS type | Rejected or secondary choice |
|---|---|---|
| Train control | Embedded hard-real-time OS with fixed-priority/preemptive scheduling and a certified safety profile | Desktop/general-purpose OS: deadline and driver interference are harder to bound. |
| Platform displays | Embedded OS or locked-down desktop/IoT image | Handheld OS is unnecessary unless the display hardware is mobile. |
| Ticket kiosks | Embedded or hardened desktop OS in kiosk mode, with signed updates and isolated payment component | Unrestricted desktop image adds services and attack surface. |
| Staff handhelds | Mobile/handheld OS with managed identity, encryption, and offline queue | Server OS is too heavy; desktop image is poorly matched to battery use. |
| Control room | Clustered general-purpose server OS with failover, replicated state, and tested recovery | One standalone mainframe-class machine is a single point of failure. |
| CCTV analytics | Multiprocessor OS on GPU/CPU servers; SMP is a sensible default, with core pinning/real-time priorities only where justified | A single-core desktop OS cannot scale the camera workload. |
| Inter-line link | Distributed-system services over authenticated, redundant network links | A link is not itself an OS; its endpoints use server/embedded systems. |

For CCTV, symmetric multiprocessing shares work across equivalent processors and is easier to scale for independent video streams. Asymmetric multiprocessing can reserve a core or processor for capture/coordination, but static roles can strand capacity and add management complexity. Use SMP with tested CPU/GPU scheduling, resource quotas, and isolated capture queues; reserve cores only if measurements show contention.

A control-room cluster should use at least two nodes, independent power/network paths, health checks, replicated durable records, fencing to prevent both nodes accepting writes after a partition, and a rehearsed failover target. A single large mainframe can offer high throughput and large memory, but it remains a failure domain unless independently replicated. If one server provides rate `R`, adding `p` processors does not guarantee `pR`; with serial fraction `s`, Amdahl's ideal speedup is `1 / (s + (1-s)/p)`. Memory capacity can grow by choosing a larger machine, but failover availability does not follow from more RAM or CPUs.

## Alternative: one mainframe-class control-room system

The mainframe alternative reduces the number of OS instances to administer and may offer large memory and I/O capacity. It still leaves a machine, firmware, power, and maintenance window as a potential single point of failure. A two-node cluster costs more and needs replication/fencing, but can move service to a survivor within a stated recovery objective. Compare total cost, tested recovery time, and application throughput under load; do not infer availability from processor count alone.
