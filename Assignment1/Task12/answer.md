# Task 12 – Re-evaluate and Adapt the Design

## A. Impact analysis

Driverless operation makes the on-board train-control computer safety-critical. It must read sensors, control traction and braking, detect faults and communicate with the control room over radio. The train OS therefore needs deterministic real-time scheduling, bounded interrupt latency, memory/time partitioning, watchdogs, secure boot, authenticated communication and fault logging.

Mobile ticketing moves passenger identity, payment-related records and analytics to a public cloud shared with partner metro lines. This affects server OS and distributed services: multi-tenant isolation, strong authentication, encryption, access control, audit, secure updates, backups and data-retention controls become essential. Radio and cloud links must be treated as untrusted networks.

## B. Evaluation of the original design

The original plan separates the train RTOS from control-room Linux and passenger services, which is a useful starting point. However, a generic embedded RTOS configuration alone is not enough to justify driverless operation. The train needs a certified safety platform, independent safety analysis, redundant sensing/control paths and a fail-safe response when radio communication is lost. Network delay must never be the only basis for a braking decision.

The control-room server design can support cloud-connected services, but sharing passenger analytics introduces privacy, tenant-isolation and availability risks. A shared database without strict isolation would be insufficient. Cloud connectivity cannot be assumed to be continuously available.

## C. Adapted design

1. **Driverless train:** Use a safety-certified RTOS on the train-control computer, with partitioning for safety control, diagnostics and non-safety functions. Keep braking and movement protection local. Use redundant sensors, watchdogs and a defined safe state for detected faults.
2. **Separation:** Where one computer hosts multiple functions, use a safety-appropriate hypervisor or hardware separation. Keep infotainment, passenger Wi-Fi and non-safety analytics outside the safety partition. Do not let these services consume unbounded CPU, memory or I/O.
3. **Radio link:** Use authenticated and encrypted communications, message freshness checks, sequence numbers and replay protection. Prioritise safety messages and monitor link health. On loss or corruption of the link, the train follows a pre-engineered safe operating procedure rather than waiting indefinitely.
4. **Passenger cloud:** Place ticketing and analytics in isolated cloud workloads with tenant separation for each partner line. Encrypt data in transit and at rest, use least-privilege service identities, maintain audit trails, and minimise or pseudonymise analytics data. Keep transaction records replicated and backed up.
5. **Control room:** Retain hardened Linux servers for fleet supervision, dispatch, monitoring and data services. Separate operational safety networks from passenger-facing and analytics networks using controlled gateways.

## D. Evidence-based defence and trade-offs

Task 9's hierarchy analysis shows why time-critical brake data must remain local: SSD, HDD and network storage are too slow and variable for immediate safety control. Task 10's measurements show that process and kernel operations add overhead, supporting a design that avoids unnecessary work in time-critical loops. These measurements are not certification evidence; the actual train platform needs worst-case response-time analysis, fault injection, hardware-in-the-loop testing and independent safety assessment.

Partitioning and certification add cost, complexity and development time. Cloud hosting improves shared capacity and analytics, but creates network-availability dependencies and increases the consequences of weak tenant isolation. Local safety control, redundant communications, staged updates and strict cloud access controls provide a better balance.

**Decision:** Modify the original design. Retain separate train RTOS and control-room Linux roles, but upgrade the train side to a certified, partitioned safety platform and redesign passenger services as securely isolated multi-tenant cloud workloads. This keeps safety decisions local while allowing shared passenger analytics across partner lines.