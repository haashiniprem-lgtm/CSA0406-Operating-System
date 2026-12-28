# Task 11 - Recommend and defend the operating-system plan

| Component | Plan | Defense / remaining risk |
|---|---|---|
| Train-control unit | Certified embedded hard-RT OS, small safety partition, watchdog and fail-safe hardware | Protects the 5 ms deadline; requires timing proof, qualified drivers, and independent safety validation. |
| Platform displays | Locked-down embedded image with remote signed content | Supports uptime and quick updates without exposing general desktop tools. |
| Ticket kiosks | Hardened embedded/kiosk OS; separate payment process and protected device path | Reduces attack surface and isolates card data; payment provider integration needs security review. |
| Handhelds | Managed mobile OS with encryption and offline queue | Fits battery use and staff mobility; lost devices and stale offline data remain risks. |
| Control room | Two or more clustered server nodes with replicated durable state and fencing | Failover reduces one-node failure risk; network partition and split-brain must be tested. |
| CCTV | SMP analytics nodes with DMA capture, GPU/CPU processing, local buffer and archive tier | Scales throughput; storage bandwidth and overload handling need measured capacity tests. |
| Inter-line/cloud link | Authenticated, encrypted, redundant distributed services | Protects shared data, but remote service failure must never block train braking. |

This plan is preferable to one desktop OS or one mainframe because it matches distinct timing, power, throughput, and availability needs. The design scales from one line to five by partitioning and replicating service roles, but scaling is not automatic: capacity, network, failover, and data-consistency tests are required.

The completed average-access program validates the specified weighted formula and shows how hit ratios change the modeled mean. Other Linux performance claims are analytical only because Linux measurements were not available on this computer. Those missing measurements are a submission limitation, not evidence that a benchmark passed.

## Alternative: one RTOS family for embedded devices

Using a common RTOS family for trains, displays, and kiosks can reduce training and toolchain variation, but each target still requires a separate verified configuration and hardware qualification. For 130 trains, signed staged updates and rollback reduce fleet-management risk. The smallest display/kiosk may inherit extra memory if the shared base image is not stripped. A faulty common update can affect the entire fleet, so use canary rollout, version pinning, independent rollback, and safety approval. A common family is reasonable; a common unreviewed image is not.
