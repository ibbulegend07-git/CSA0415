# Task 11 – Recommend and Defend the Operating-System Plan

## 1. Recommended operating-system plan

| Environment | Recommended OS and structure | Main services and protection | I/O approach |
|---|---|---|---|
| On-board train control | Certified RTOS, small modular or partitioned kernel | Deterministic scheduling, bounded interrupt latency, watchdogs, memory protection, privilege separation, safety logging | Interrupts for urgent sensors; DMA for bulk data; local fail-safe control |
| Station equipment (gates, displays, kiosks) | Embedded RTOS or hardened embedded Linux, based on criticality | Device authentication, least privilege, secure boot, signed updates, process isolation | Interrupts for card readers and sensors; DMA/network drivers where useful |
| Control-room servers | Hardened Linux server OS with modular kernel and isolated services | Scheduling, networking, storage, monitoring, access control, encryption, audit, redundancy | DMA-backed network/storage I/O and interrupt-driven notifications |
| CCTV recording and analytics | Hardened Linux with separate recording/analytics services | Service isolation, role-based access, encryption and retention controls | DMA and ring buffers for camera streams; asynchronous disk/network I/O |
| Passenger-data services | Hardened server OS with database services in isolated VMs/containers | Strong identity/access control, encryption, audit and backups | Network I/O, buffered storage and replication |

Safety-critical train control must not share an unrestricted general-purpose environment with passenger-facing or entertainment software. Separate partitions or physical controllers reduce interference.

## 2. Services and protection

The train RTOS needs deterministic task scheduling, interrupt handling, timers, inter-process communication, memory protection and watchdog recovery. Only trusted kernel/driver code should execute privileged instructions. Safety tasks need fixed priorities and analysed worst-case execution times; a runaway lower-priority task must not block brake-control work.

Station devices need secure boot, signed firmware, least-privilege accounts and controlled maintenance access. Control-room and passenger-data servers need network isolation, authenticated administration, encryption, patching and monitored backups. Drivers should validate device input and use DMA protections such as an IOMMU where supported.

## 3. I/O plan

- Brake and train-state sensors: interrupt-driven input with bounded response; local processing and redundant safety paths.
- CCTV: DMA to memory buffers, then asynchronous writes to SSD/HDD.
- Smart-card readers: interrupts or event-driven I/O for card arrival, with durable transaction writes.
- Timetable displays: cached reads from local RAM, with versioned updates from central services.
- Control-room networking: DMA-capable network interfaces, queues and traffic prioritisation.

## 4. Limitations and risks

A certified RTOS and safety hardware cost more and need specialist engineering. Certification does not remove software defects, configuration errors or sensor failures. Central services can be affected by network outages, cyberattacks or database failures. Backups and redundancy must be tested. A train must retain safe local operation if the control-room link is lost.

## 5. Scale to five lines

The plan can scale to five lines with isolated control domains, redundant control-room services, capacity planning, monitored network links and common interfaces. Timetable and passenger systems can share replicated services, but safety control must remain segmented by train and line. Capacity tests should cover peak passenger loads and simultaneous CCTV streams. Rollouts should be staged line by line with rollback capability.

## 6. Alternative: one RTOS family for 130 trains and other devices

One RTOS family can reduce training, tooling and maintenance variation. Each hardware type still needs a validated configuration, driver set and safety assessment. A common update creates a correlated-failure risk: a faulty release could affect many trains and devices. Use staged deployment, signed packages, hardware-in-the-loop tests, canary trains, rollback images and independent safety approval. The smallest device may not have enough RAM/flash for every feature, so build a minimal configuration.

**Evaluation:** A shared RTOS family is reasonable for compatible embedded devices, but not as one identical image. Keep separate profiles and release channels, and avoid simultaneous fleet-wide updates. Central configuration can manage 130 trains, but safety validation remains necessary for each hardware/configuration target.