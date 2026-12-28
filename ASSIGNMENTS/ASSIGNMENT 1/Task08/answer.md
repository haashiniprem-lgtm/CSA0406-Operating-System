# Task 8 - Evaluate CPU states and protection

User mode restricts privileged operations; kernel mode permits them. A mode bit and privilege checks make the distinction enforceable. A system call or exception enters the kernel through a controlled trap. Hardware interrupts report asynchronous events such as a sensor or timer; the timer interrupt lets the scheduler regain control if a process runs too long. A trap is synchronous with the current instruction, such as a system call or fault.

If ordinary software could disable interrupts or halt the processor, a faulty or malicious program could prevent the safety controller from servicing a hazard. Only privileged kernel code should perform such operations, and the safety design should use watchdogs and independent fail-safe hardware. Base/limit registers or, in modern systems, paging/MMU mappings isolate each process. The kernel validates mappings and permissions before allowing access; user-space pointers must not be trusted merely because an application supplied them.

## Polling alternative

At a 5 ms polling interval, a hazard arriving just after a poll can wait nearly 5 ms before detection, plus processing time. The prompt's illustrative 20 microsecond interrupt latency is 0.020 ms. Comparing only those stated delays, the worst-case polling wait is 250 times the interrupt latency (`5 ms / 0.020 ms = 250`). Polling also consumes CPU cycles and power while repeatedly checking an unchanged input. Interrupts reduce idle checking but require bounded interrupt handling, priority control, and protection against interrupt storms. The 5 ms brake deadline must include sensor, interrupt, scheduling, decision, and actuator delays, not only interrupt latency.
