# Task 3 - Evaluate operating-system structures

| Structure | Reliability and fault containment | Performance | Updates/maintenance |
|---|---|---|---|
| Simple monolithic | Many services share kernel privilege; a defective driver can crash the whole system | Fast direct calls and low IPC overhead | Small conceptual structure, but changes can affect the whole kernel |
| Layered | Interfaces between layers clarify responsibilities; a lower-layer failure can still affect upper layers | Layer crossings can add overhead | Easier to reason about and test layer by layer |
| Microkernel | Keeps core scheduling, IPC, and low-level functions small; services/drivers can run as separate processes | Message passing and context switches may cost more | Faulty user-space service can often be restarted without replacing the kernel |
| Modular kernel | Core kernel plus loadable modules; modules remain privileged and can still crash it | Near-monolithic performance when loaded | Drivers can be loaded/updated separately, subject to compatibility and reboot constraints |
| Hybrid | Combines selected microkernel/layered ideas with a larger privileged kernel | Seeks a balance | Complex implementation and large trusted base |

For the train controller, prefer a microkernel-based or partitioned RTOS, provided the exact product is certified for the safety case and the message paths meet the 5 ms bound. QNX Neutrino is an example of a message-passing microkernel design; FreeRTOS is a small RTOS kernel, not the same architecture as QNX. For the control-room server, a supported modular Linux or Windows Server configuration is defensible: it offers broad drivers and service ecosystem, while cluster software handles failover. Linux is commonly described as a modular monolithic kernel. Windows uses a hybrid structure. Android uses the Linux kernel plus HAL/framework layers and modular components. These labels are simplified architecture descriptions, not complete proofs of reliability.

## Alternative: monolithic train-control kernel

A monolithic implementation can complete an internal service call without an extra user-space message exchange, lowering normal-path overhead. A microkernel may require IPC and context switches, so its service request time is roughly `T_IPC + T_server + T_return` rather than one in-kernel path. However, lower average latency does not prove a hard deadline; worst-case blocking and interrupt latency must still be bounded. A monolithic kernel can use less IPC-related memory, but its privileged code and drivers form a larger trusted fault domain. A faulty driver can corrupt kernel memory or stop the whole controller. The decision should use certified worst-case execution and fault-containment evidence, not the word “microkernel” alone.
