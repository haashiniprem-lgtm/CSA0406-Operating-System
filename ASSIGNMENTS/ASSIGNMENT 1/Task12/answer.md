# Task 12 - Day-4 Design Challenge: re-evaluate and adapt

## Decision: modify the original plan

Retain the certified hard-real-time safety core, the control-room cluster, hardened kiosks, managed handhelds, and separated CCTV service. Modify onboard computing to support driverless operation and add a cloud-facing passenger-data architecture outside the safety loop.

### A. Impact analysis

Driverless operation increases the importance of sensor fusion, control-loop determinism, fault containment, redundant safety channels, health monitoring, and radio-link loss behavior. A single general-purpose onboard OS is not suitable for both safety control and passenger infotainment. Cloud-hosted passenger analytics adds identity, privacy, network availability, tenant isolation, and data-retention concerns. A cloud service must not become a prerequisite for local braking or safe stopping.

### B. Evaluate the original design

The original hard-RT OS plan can remain for the onboard safety function if the chosen certified platform and hardware meet the full hazard-response budget and are revalidated for driverless sensors. Its original connectivity assumptions need modification: a radio link is variable and can be unavailable, so train safety must continue autonomously with a defined degraded mode. The clustered control room remains useful, but it cannot replace onboard decisions when radio is delayed. A local safety partition should be isolated from passenger services.

### C. Adapted design

Use a certified RTOS/microkernel or partitioned hypervisor onboard. Allocate a high-assurance safety partition to braking and movement authority, a separate communications partition to authenticated radio messages, and a non-safety partition to diagnostics/passenger information. Add redundant sensors/controllers, secure boot, signed updates, watchdogs, and a safe stop on loss of required evidence. Keep passenger analytics in a distributed cloud backend behind authenticated APIs, encrypt data in transit/at rest, minimise retained identifiers, apply tenant isolation and audit logs, and queue non-critical uploads during outages.

### D. Evidence-based defense

The decision is “modify” rather than replace: the safety deadline and embedded design principle remain, while the changed driving mode requires stronger redundancy, isolation, and fault handling. Cloud analytics improves cross-line reporting but increases exposure and availability dependencies. Keeping the cloud off the brake-control path bounds that risk. The exact controller, radio timeout, failover thresholds, cryptographic profiles, and safety case need instructor/operator requirements and hardware testing; the present assignment scenario alone cannot certify them.
