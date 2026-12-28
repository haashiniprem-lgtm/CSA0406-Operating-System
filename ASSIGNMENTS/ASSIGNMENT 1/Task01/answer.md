# Task 1 - Evaluate the requirements of each computing environment

## Ranked requirements

| Environment | Priority order | Reason |
|---|---|---|
| On-board train control | 1. Bounded response and fail-safe correctness; 2. availability; 3. security; 4. modest throughput | A hazard command has a stated 5 ms deadline. Average speed is insufficient; worst-case response must be bounded. Passenger safety dominates convenience features. |
| Platform displays | 1. availability; 2. timely updates; 3. manageable content throughput; 4. security | A stale display is disruptive but does not have the same hard deadline as braking. It should recover independently after a display-process fault. |
| Ticket kiosks | 1. payment/data security; 2. transaction integrity and availability; 3. interactive response; 4. low maintenance burden | A kiosk must protect card data and avoid duplicate/lost transactions. A human-facing response target can be soft real-time. |
| Staff handhelds | 1. battery life; 2. secure identity/data; 3. availability including offline work; 4. responsive UI | Devices must last a 10-hour shift. Caching work locally helps in radio dead zones but must reconcile safely. |
| Control-room server | 1. availability and consistency; 2. security; 3. predictable service latency; 4. throughput | Timetable and train-state data coordinate the line. A failover system must avoid split-brain updates. |
| CCTV analytics | 1. input/output throughput; 2. scalable parallel compute; 3. storage bandwidth; 4. bounded but soft latency | Hundreds or thousands of camera streams are bandwidth-heavy. Video analytics can tolerate a small delay more readily than train control. |
| Inter-line/data link | 1. integrity and authentication; 2. availability; 3. bounded communication delay; 4. throughput | Links can fail or be delayed. Safety control must not depend on a remote passenger-data service. |

## Conflicts and history

Hard deadlines conflict with general-purpose background services, paging, unbounded I/O waits, and opportunistic updates. Availability can conflict with consistency during a network partition. Higher throughput from sharing a processor can increase timing interference. The lessons are to keep safety functions small and predictable (real-time and embedded-system ideas), isolate services (multiprogramming and protection), use time-sharing for operator consoles, apply mobile power management to handhelds, and use distributed/clustered designs for shared non-safety data.

Safety-critical items are the brake-control path, hazard input, and any onboard state used to decide whether a train may move. Displays, ticketing, analytics, and cloud reporting must not block or alter that path.

## Alternative: one desktop OS on every device

A desktop scheduler may provide good average response but ordinarily does not prove a finite worst-case bound. The brake deadline therefore cannot be defended unless the OS, hardware, drivers, workload, and configuration have a validated hard-real-time guarantee. A shared desktop image also carries unnecessary UI, update, storage, and background services on small devices. One image can simplify fleet administration, but exceptions and safety certification still create per-device complexity. Illustrative sizing (not a vendor specification): a kiosk desktop may need several GB of RAM and tens of GB of storage, while a reduced display controller may be designed for hundreds of MB and a few GB. Memory and boot cost must be measured on selected hardware.
