# Task 4 - Evaluate operating-system services

| Environment | Include | Reduce or exclude |
|---|---|---|
| Train control | RT scheduler, timers, bounded I/O, memory protection, watchdog, secure boot, safety diagnostics | General desktop UI, package manager, broad filesystem, web browser, nonessential daemons, unbounded network calls |
| Platform display | UI/rendering, signed content update, watchdog, remote status, access control | Payment functions and general admin shell in normal operation |
| Ticket kiosk | UI, program execution, secure storage, payment communication, logging, update/rollback, process isolation | Unneeded developer tools, services, and user-installed software |
| Staff handheld | UI, device I/O, encrypted local queue, communication, authentication, battery/power management | Unneeded server services and always-on high-power jobs |
| Control room | Process, file, network, resource, accounting, monitoring, protection, recovery, and cluster services | Uncontrolled admin access; optional consumer UI components |
| CCTV | High-throughput device I/O, DMA, storage, process control, health reporting, network services | Ticketing/payment stack and interactive desktop services on ingest nodes |
| Inter-line endpoints | Authenticated communication, encryption, access control, logging, retry and rate limits | Safety-critical reliance on remote services |

The brake controller should retain only services in its verified execution path. “Remove” does not mean remove protection: memory isolation, watchdogs, safe update/rollback, and diagnostic recording remain essential. The control server needs durable filesystems, access control, audit/accounting, network communication, resource management, process supervision, error detection, backup, monitoring, and cluster failover.

Kiosk payment isolation uses separate OS processes/address spaces, least-privilege identities, protected device access, encrypted transport/storage, restricted IPC, and a payment component that cannot expose card data to the public UI. Paging/MMU protection prevents an ordinary kiosk application from reading another process's private address space; permissions and device mediation are also required.

## Alternative: full desktop OS on every kiosk

A full desktop image can add convenience and driver compatibility but also adds services, storage, startup work, patch volume, and attack surface. Quantify those costs on the selected hardware. As a planning assumption only, a reduced embedded image might target hundreds of MB to around 1 GB RAM and a few GB storage, while a desktop image may require multiple GB RAM and tens of GB storage; the exact delta depends on edition and installed features. Measure boot-to-ready time and monthly patch count rather than inventing a universal number. A locked kiosk account, secure boot, signed updates, and rollback still apply.
