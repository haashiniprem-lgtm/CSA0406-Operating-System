# Task 9 - Evaluate the memory hierarchy and I/O systems

## Representative hierarchy

| Level | Illustrative access time | Typical capacity scale | Metro use |
|---|---:|---:|---|
| CPU registers | sub-ns | bytes to a few hundred bytes per core | Current control calculations |
| L1/L2 cache | about 1-10 ns | tens of KB to a few MB per core | Hot timetable/index and sensor state |
| Shared last-level cache | about 10-40 ns | several MB to tens of MB | Shared route and train state |
| DRAM | about 50-150 ns | GB to TB across server | Active timetable, process working sets |
| NVMe SSD | about 50-200 us | hundreds of GB to several TB | Durable logs and recent recordings |
| HDD | about 5-15 ms | several TB to tens of TB | Long-term CCTV archive |
| Network storage | sub-ms to many ms | scalable | Replicated backups and cold archive |

These are representative orders of magnitude, not guaranteed hardware measurements. Cache/register values depend on CPU and access pattern; SSD/HDD and network values depend on device, queue depth, and load. The supplied code gives the exact teaching-model values: cache 1 ns, memory 100 ns, SSD 100,000 ns.

Keep the current timetable and indexes in RAM with a durable, replicated SSD-backed source. Keep smart-card transaction records in an authenticated, durable database with an in-memory cache and append-only audit path. Store CCTV in bounded DRAM/ring buffers, use DMA to move camera data, write recent video to fast local storage, and archive to HDD/network storage. Keep brake-sensor input and control state in locked, bounded onboard memory; the safety loop must not wait on network or disk.

Programmed I/O is simple but occupies the CPU copying each datum. Interrupt-driven I/O lets the CPU run other work until a device event. DMA is the right fit for high-volume CCTV because a controller transfers blocks between device and memory with fewer per-word CPU interventions; the CPU still configures, checks, and handles completion/error interrupts.

## Completed average access time calculation

`average_access.c` implements `h1*t1 + (1-h1)*(h2*t2 + (1-h2)*t3)`.

| Case | Cache hit | Memory hit | Average |
|---|---:|---:|---:|
| A | 90.0% | 99.00% | 110.800 ns |
| B | 98.0% | 99.90% | 4.978 ns |
| C | 99.0% | 99.99% | 2.090 ns |

In case A, the SSD miss path contributes 0.10 x 0.01 x 100,000 ns = 100 ns of the 110.8 ns mean. At case A, raising the cache hit ratio from 90% to 91% reduces the mean by 10.98 ns; raising the memory hit ratio from 99.0% to 99.1% reduces it by 9.99 ns. For these exact assumptions, the 1 percentage-point cache improvement is slightly more valuable. These are modeled values, not physical measurements.

For a 2 GiB (2,147,483,648 byte) file and one interrupt per 4-byte word, interrupt-driven I/O would produce 536,870,912 interrupts. At 2 us CPU time per interrupt, that is 1,073.741824 seconds, or about 17.90 minutes of CPU time. DMA uses block/ring buffers and a small number of setup/completion/error interrupts; it needs buffer memory (for example, a bounded multi-buffer ring) but avoids per-word CPU interruption.
