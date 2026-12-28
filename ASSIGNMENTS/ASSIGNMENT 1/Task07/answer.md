# Task 7 - Evaluate system programs, design, and implementation

System programs include file tools, status/monitoring utilities, editors and file modifiers, compilers and libraries, loaders/linkers, communication tools, and background services/daemons. They are user-space conveniences and management programs; the kernel supplies lower-level mechanisms.

**Policy** chooses what should happen; **mechanism** makes it possible. For CPU scheduling, a mechanism is the timer interrupt/context switch while a policy chooses fixed priorities or fair shares. For memory protection, the mechanism is page-table/MMU checks while policy assigns address-space permissions and user identities.

For train control, choose a small C-based, safety-certified RTOS and use only a small amount of assembly for startup or architecture-specific operations. C is more portable and reviewable than an all-assembly kernel; Rust could reduce some memory-safety faults but requires qualified tooling and a safety case. For control-room systems, Linux is largely implemented in C with limited assembly; user-facing services may use C++ or other managed languages where operational support and security review are strong. The language decision must include the team's ability to verify and maintain the code.

### Boot flow

```text
Power-on -> firmware/UEFI self-test -> boot manager/loader -> kernel + initrd
         -> kernel initializes CPU/memory/drivers -> PID 1 (init/systemd)
         -> service manager starts cluster, network, and metro applications
```

A loadable kernel module can add a driver or subsystem to a running kernel. It executes with kernel privilege, so a module fault can still harm the kernel; signed, versioned modules and controlled change windows are required. The Linux `dmesg` command reads the kernel ring buffer; `systemd-analyze time` reports boot-phase timing when systemd is the manager. The included `boot_evidence.sh` collects these on a Linux host. No Linux boot capture is claimed here.

## Alternative: all-assembly kernel

Assembly can expose processor instructions directly and may help a small startup path, but hand-written code is not automatically faster after a C compiler optimizes hot paths. Assembly is architecture-specific, harder to review and debug, and tends to raise the cost of porting and fault correction. Code size is workload/compiler dependent; an assembly kernel is not guaranteed smaller. C plus limited assembly is the better default, subject to measured timing and certification.
