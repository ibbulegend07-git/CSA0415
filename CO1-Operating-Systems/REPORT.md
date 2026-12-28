# CO1 – Operating Systems Assignment Report
## Evaluate and Justify the Operating-System Design of a Smart Hospital

**Student:** Mohammed Ibrahim F  
**Register Number:** 1911260134  
**Programme:** B.E. Computer Science and Engineering (CSE Core)  
**Institution:** Saveetha Institute of Medical and Technical Sciences (SIMATS)  
**Course:** CSA04 – Operating Systems  
**Assignment:** CO1 – Individual Assignment  
**Total Marks:** 50 | **Bloom’s Level:** K5 – Evaluate

## Executive Summary

This report evaluates an operating-system plan for a 500-bed smart hospital. A single general-purpose OS is not suitable for every component: bedside alarms require predictable deadlines, tablets need low power consumption, workstations need interactive performance, and servers need high availability and throughput.

The recommended design uses a small real-time operating system (RTOS) for bedside monitors, a secure mobile OS for nurses’ tablets, a desktop OS for clinical workstations, a symmetric multiprocessor (SMP) OS for MRI processing, and a clustered database service with fail-over. Partner hospitals connect through secure distributed services. The design is modified to support home monitoring and cloud-hosted records.

## Task 1 – Evaluate the Requirements of Each Computing Environment

Requirements are ranked by the harm caused if they are not met. A bedside monitor has a strict 10 ms alarm target, so deterministic response is more important than throughput or rich user-interface features.

Key conflicts include hard deadlines versus maximum throughput, encryption and validation overhead, battery conservation versus peak performance, and replication traffic versus availability. Patient-safety-critical requirements are the monitor alarm deadline, reliable sensor acquisition, correct patient identity, and availability and integrity of clinical records.

Historical operating-system lessons remain useful: batch systems suit offline backups and scheduled analytics; time-sharing supports many clinicians on shared servers; personal-computer systems provide interactive workstation use; and mobile systems add power management and wireless connectivity. None alone replaces a hard RTOS for alarm handling.

**Alternative – one general-purpose OS everywhere:** Ordinary scheduling may give good average response but does not guarantee a strict 10 ms worst-case deadline. Heavy I/O or CPU load can delay an application. A configured RTOS provides bounded priority scheduling and interrupt latency. A desktop OS also needs more RAM, storage and background CPU than a small embedded RTOS. One image simplifies administration but increases hardware mismatch, attack surface and common-mode failure risk. Therefore, one OS for every device is rejected.

**Complexity:** Copying n bytes in chunks of b bytes requires O(n/b) read operations and O(n) total data movement. This does not change the fact that a general-purpose OS alone cannot guarantee the alarm deadline.

## Task 2 – Judge the Type of Operating System for Each Environment

Use symmetric multiprocessing (SMP) for the MRI server: processors share memory and the OS schedules work across CPUs, simplifying load balancing. Asymmetric multiprocessing assigns fixed processor roles and can suit specialised embedded designs, but is less flexible for changing MRI workloads.

Use a cluster of smaller database nodes with replicated data, health checks, quorum/fencing and tested fail-over. A single large multiprocessor server can offer high throughput but remains a single point of failure if its motherboard, power supply, OS or storage fails.

**Alternative – one large database machine vs cluster:** A large SMP server may cost less to operate and scale well for parallel workloads. Speed-up is not linear because of serial work, lock contention and memory bandwidth. A cluster adds network and replication overhead but can continue after a node failure. A cluster distributes memory and workload; it does not automatically create one shared-memory space.

**Complexity:** An ideal parallel workload on p processors has a lower-bound execution time near O(n/p), but serial sections and communication limit the gain. Replication adds communication proportional to updates.

## Task 3 – Evaluate Operating-System Structures

Linux is generally a monolithic but modular kernel. Windows uses a hybrid kernel architecture. Android uses the Linux kernel with a layered application framework and hardware abstraction. FreeRTOS is a small real-time kernel used in embedded systems; QNX uses a microkernel architecture.

For bedside monitors, select a certified/validated microkernel RTOS with bounded scheduling, a minimal driver set and an independent watchdog. For the database, select a mature modular Linux or supported enterprise OS because throughput, storage drivers, observability and clustering support matter.

**Alternative – monolithic kernel on bedside monitors:** A monolithic kernel may complete a service with fewer message-passing steps. A microkernel may send a request to a user-space server and wait for a reply, adding context switches and messages. However, it isolates more services outside the privileged kernel and can contain a faulty driver. Exact latency must be measured against the 10 ms deadline. For patient safety, fault isolation is preferred if measured worst-case latency meets the deadline.

## Task 4 – Evaluate the Services an Operating System Must Provide

A monitor can omit a desktop shell, printing, broad peripheral support, unnecessary multimedia services and user-installed applications. It must retain secure boot, authentication, reliable sensor drivers, alarm handling, time synchronisation, audit logging and safe update/rollback. The database must retain access control, transaction management, durable storage, backups, encryption, auditing, communication and error recovery.

Protect patient records with authenticated users and services, role-based access control, least privilege, process isolation, file permissions/ACLs, encryption at rest and in transit, audit trails and database record-level authorisation where appropriate.

**Alternative – full desktop OS on tablets:** A desktop installation adds background services, drivers, indexing, update components and larger applications. These consume storage and RAM, increase boot time and create background wake-ups, reducing battery life. A managed mobile OS with clinical applications, restricted installation, encrypted storage and centrally controlled updates is preferable. The footprint must be measured on the target tablet rather than invented.

## Task 5 – Examine System Calls

System calls are the controlled boundary through which a user program requests kernel services. Categories include process control (fork, exec, wait, exit), file management (open, read, write, close), device management (ioctl and device I/O), information maintenance (getpid and clock/time calls), communication (socket, send, receive, pipe) and protection.

### What happens during read()

1. The application calls the C library wrapper read(fd, buffer, count).
2. The wrapper places the system-call number and arguments in architecture-defined registers or memory.
3. A trap/syscall instruction transfers control to the kernel and changes the CPU to privileged mode.
4. The kernel validates the file descriptor, permissions and user buffer, then obtains data from a file, device or cache.
5. The kernel copies available data to the user buffer, updates the file position and returns a byte count or error.
6. The CPU returns to user mode and the wrapper returns to the application.

Parameters may be passed in registers, through a pointer to a memory block, or using the stack, depending on the processor ABI. The kernel validates user pointers.

Use `strace -e trace=openat,read,write,close ./program` to inspect file-related system calls, or `strace -c ./program` for a summary.

**Alternative – stdio vs direct system calls:** stdio adds a user-space buffer. fread() can satisfy multiple application reads from that buffer and refill it with a larger read(); fwrite() batches small writes. With an approximately 4096-byte library buffer, refills are roughly O(n/4096), rather than O(n/b) for direct b-byte reads. The library buffer uses O(4096) extra memory per stream. Direct system calls offer control but small chunks can cause more kernel transitions.

## Task 6 – Evaluate the Cost of System Calls

A system call costs more than an ordinary function call because it crosses the user/kernel privilege boundary, validates arguments and permissions, may switch execution context, and may wait for a device or filesystem. Cost depends on CPU, kernel, cache state and I/O device.

The included C program copies a 10,000-byte file using 1-, 512- and 4096-byte buffers. Expected read-call counts are 10,001, 21 and 4. A 4096-byte buffer is a good choice among the three required sizes because it sharply reduces read calls with little memory cost. In the separate 64 MiB cached-file benchmark, 1 MiB was fastest by median time (0.016385 s), followed by 64 KiB (0.023841 s) and 4 KiB (0.042986 s). Thus 1 MiB was the best measured option in this sandbox test; validate it against the actual backup workload before deployment.

**Alternative – mmap():** mmap() maps file pages into a process's virtual address space. It can avoid explicit read() calls for each refill and may reduce copying. Mapping/unmapping still require system calls and page faults occur on first access. It is not automatically faster; benchmark the target workload.

## Task 7 – Evaluate Process-Control System Calls

fork() creates a child process with a separate process identity and a copy-on-write view of the parent's address space. exec() replaces the current process image with a new program. wait()/waitpid() collects a child's termination status. exit() terminates a process and makes its status available to the parent.

A shell parses a command, flushes buffered output, forks a child, and the child calls exec to run the command. The parent waits and obtains the exit status. A zombie is a terminated child whose status has not been collected; wait() removes this state. An orphan is a child whose parent exits first and is adopted by the system's designated reaper. fork() followed by exec() gives the shell control over setup, redirection and pipelines.

**Alternative – posix_spawn() or threads:** posix_spawn() combines process creation and execution with less application-visible setup. Threads share an address space and resources, so starting them is generally lighter, but they do not provide the same memory isolation. Processes are safer for independent, untrusted commands.

## Task 8 – Evaluate CPU States and Protection

User mode restricts applications from executing privileged instructions or directly controlling hardware. Kernel mode lets the OS manage memory, devices, interrupts and scheduling. A hardware mode bit identifies the privilege level. A system call or trap deliberately transfers control to the kernel; an interrupt signals an external event; a timer interrupt lets the scheduler regain control.

If a monitor application could disable interrupts, it might prevent sensor events, timers or alarms from being serviced, causing missed deadlines. Hardware memory protection, virtual address spaces and page permissions prevent one process from reading or writing another process's memory unless access is granted.

**Alternative – polling vs interrupts:** With polling every T milliseconds, worst-case detection delay is approximately T plus processing time and average waiting is about T/2 for uniformly timed events. Polling also consumes CPU and power. Interrupt-driven acquisition notifies the CPU when data is ready; latency depends on interrupt delivery, masking, higher-priority work and handler execution. Use interrupt-driven acquisition with measured worst-case response and a bounded high-priority handler for the 10 ms requirement. Polling may remain as a low-rate health check.

## Task 9 – Evaluate the Memory Hierarchy and I/O Systems

Indicative access ranges and capacities are summarised below; actual values depend on hardware, queue depth, network and cache state.

| Level | Typical access time | Typical capacity | Hospital use |
|---|---:|---|---|
| CPU registers | <1 ns | Bytes to KB per core | Current instructions and operands |
| L1/L2/L3 cache | ~1–30 ns | KB to tens of MB | Frequently used code, indexes and data |
| Main memory (DRAM) | ~50–150 ns | GBs | Active DB cache, MRI working sets and OS |
| NVMe SSD | ~10–100 µs | Hundreds of GB to TBs | Database files, logs and recent imaging |
| Hard disk | ~3–15 ms | TBs | Bulk archive and backup tiers |
| Network/object storage | ~0.5 ms to tens of ms or more | Scalable | Replicated records, long-term imaging and remote backup |

Keep monitor readings in a local bounded buffer for immediate alarms and send them to durable time-series storage. Keep active patient records and database indexes on redundant low-latency SSD storage, with backups and replicas. Keep MRI working data in RAM during processing, recent scans on fast SSD and older scans in managed archival storage. Encrypt and replicate patient records.

Programmed I/O makes the CPU repeatedly move data and suits small/simple transfers. Interrupt-driven I/O lets a device notify the CPU when work completes. DMA transfers blocks between a device and memory with limited CPU involvement. DMA is preferred for high-volume MRI image transfers; use bounded, pinned buffers and completion interrupts.

**Alternative – interrupt per word vs DMA:** For a 500 MB image and 4-byte words, interrupt-per-word I/O would require approximately 500,000,000 / 4 = 125,000,000 interrupts. This creates enormous interrupt-handling overhead. DMA transfers large blocks with a small number of completion interrupts, reducing CPU involvement, though it needs managed buffers and descriptors.

## Task 10 – Measure and Compare

Measurements below were collected in the available Debian Linux sandbox, not on the student's personal device. Kernel, CPU, storage, cache state and background load affect results. The 10,000-byte test produced 10,001, 21 and 4 read() calls for 1-, 512- and 4096-byte buffers, counting the final EOF read. The 64 MiB copy test (three runs) had median elapsed times of 0.042986 s (4 KiB), 0.023841 s (64 KiB) and 0.016385 s (1 MiB). The file was page-cached, so these are not cold-disk results.

Five runs of the 1,000-item benchmark gave median times of 0.061767 s for processes and 0.049574 s for threads; observed ranges overlapped and varied with shared-host scheduling. The benchmark command's maximum RSS ranged from 8,448 to 8,704 KiB; this is not the sum of all child-process memory. Threads share an address space, while processes have separate address spaces and stronger fault isolation.

**Alternative – threads instead of processes:** Threads share code, data and open resources, needing a stack and thread-control data rather than a separate full address space. Processes have separate virtual address spaces, although fork() commonly uses copy-on-write. Therefore, 1,000 threads usually use less memory and may be faster to create, but shared-memory synchronisation and weaker fault isolation are trade-offs. Measure both on the same host and workload.

## Task 11 – Recommend and Defend the Operating-System Plan

Separate safety-critical alarm processing from general-purpose workloads to reduce interference and limit failures. Risks include monitor firmware defects, incorrect time synchronisation, network outages, ransomware, misconfigured access controls, replication lag and failed updates. Mitigations include safety validation, staged rollouts, backups, tested recovery, network segmentation, monitoring and incident exercises.

For three hospitals, each site should retain local critical services and continue essential operations during WAN failure. Shared records should use a distributed architecture with clear ownership, secure APIs, replication policies and conflict handling. A remote link must never be required for a bedside alarm.

**Alternative – virtual machines on two large servers:** VMs improve consolidation, deployment and isolation but add hypervisor scheduling, virtual I/O and resource-contention overhead. Two servers provide redundancy only when workloads, storage, networking and fail-over are correctly configured and tested. Bedside monitors should not run as VMs on shared servers because network and hypervisor scheduling cannot provide the same deterministic local 10 ms alarm path. Server-side database and application services may be virtualised with reserved CPU/memory, anti-affinity, redundant storage and tested recovery.

## Task 12 – Day-4 Design Challenge: Re-evaluate and Adapt the Design

### A. Impact analysis
Home monitoring adds untrusted networks, variable latency, intermittent connectivity, device diversity and physical exposure outside the hospital. The local monitor RTOS remains appropriate for acquiring readings and generating alarms, but communication, identity, encryption, secure updates and offline buffering must be strengthened. Cloud-hosted records require distributed multi-site services with cloud identity, access control, audit and backup.

### B. Evaluation of the original design
The original design can support the change only after modification. A home device cannot rely on internet connectivity for a local safety alarm; it must detect urgent conditions locally and queue readings while offline. Cloud record access improves sharing and scalability, but internet latency and outages mean remote services cannot be part of the 10 ms alarm loop. Home networks and devices increase security risks.

### C. Adaptation / redesign
- Retain a small embedded RTOS on bedside and home-monitor devices.
- Use local threshold detection, watchdogs, secure boot, signed firmware and encrypted local storage.
- Add authenticated encrypted communication to a gateway/cloud ingestion service.
- Buffer readings locally and forward them securely when connectivity returns.
- Move shared records to a resilient cloud-hosted distributed database/service with multi-zone replication, backups, access policies and auditable APIs.
- Use strong device identity, certificate rotation, mutual TLS, least-privilege service accounts, role-based clinician access and encryption at rest.
- Keep hospital-local services and emergency workflows available during cloud or WAN outages; reconcile queued non-urgent readings when connectivity returns.

### D. Evidence-based defence
The decision is **MODIFY**, not retain unchanged or redesign everything. The real-time local alarm architecture is retained because its deadline and safety role have not changed. Communication, identity, update and storage layers are modified for home networks and cloud records. This preserves local safety while enabling remote monitoring and cross-hospital sharing. Trade-offs include network dependence for shared records, additional security administration, replication delay and operating cost. Controls include local fail-safe operation, encryption, authentication, redundancy, monitoring and tested disaster recovery.

## Conclusion

A smart hospital should not force every device to use the same operating-system type. Match the OS to each workload: hard real-time embedded systems for alarms, managed mobile systems for tablets, desktop systems for clinicians, SMP systems for imaging, and clustered/distributed services for records. Modify the design for home monitoring and cloud records while keeping alarm decisions local.

## References

1. Silberschatz, A., Galvin, P. B., and Gagne, G., *Operating System Concepts*, Wiley.
2. Tanenbaum, A. S., and Bos, H., *Modern Operating Systems*, Pearson.
3. Linux man-pages project: read(2), write(2), fork(2), execve(2), waitpid(2), mmap(2), strace(1).
4. POSIX specifications for process creation, file I/O and threads.

**Academic integrity note:** This report is a worked draft. Run the programs, collect your own measurements, verify the environment details and be prepared to explain the design and code during the assignment viva.


## Linux Execution Record

**Environment:** Debian GNU/Linux 13 (trixie), Linux 6.18.64 x86_64, GCC 14.2.0, AMD EPYC 9V74, 5 CPUs visible to the process.

### Task 6 – exact expected output

Compiled with `gcc -std=c11 -Wall -Wextra -O2 src/copy.c -o copy`. The input was created as a 10,000-byte file.

```
buffer     1 bytes: 10001 read() calls
buffer   512 bytes:    21 read() calls
buffer  4096 bytes:     4 read() calls
```

The read counter includes the final read() that returns EOF. The corresponding write() calls were 10,000, 20 and 3.

### Task 7 – verified process output

```
shell: running job 1
42
job 1 exit status 0
shell: running job 2
job 2 exit status 3
```

A separate fork/stdio demonstration redirected output to a file and printed the pending line twice because both the child calling exit(3) and the parent flushed their inherited copies of the pre-fork stdio buffer.

### Task 10 – process/thread results

Five runs of 1,000 process creations (fork + wait) and 1,000 thread creations (pthread_create + join):

| Workload | Median time | Range |
|---|---:|---:|
| 1,000 processes | 0.061767 s | 0.042581–0.235695 s |
| 1,000 threads | 0.049574 s | 0.028945–0.101714 s |

### Evidence limitation

strace was not installed in the sandbox and package indexes were unavailable during setup. No strace output is claimed. Run `strace -c -e read,write ./copy` on a Linux host with strace installed. The recorded runs were performed in the available sandbox after the user authorised execution; they are not represented as measurements from the student's personal device.


## Appendix – strace analysis (illustrative, not an executed trace)

The available Debian sandbox did not have strace installed, and package installation could not reach the Debian package repositories. Therefore, no captured strace output or measured syscall summary is claimed.

For a 10,000-byte input file, the copy loop's expected calls are:

| Buffer size | Data read() calls | Final EOF read() | Expected data write() calls* |
|---:|---:|---:|---:|
| 1 byte | 10,000 | 1 | 10,000 |
| 512 bytes | 20 | 1 | 20 |
| 4096 bytes | 3 | 1 | 3 |

*Assumes each write completes the requested chunk in one call. Short writes and interruptions can change actual counts. The program counter includes the final EOF read. A whole-process strace summary may also include loader/runtime reads and terminal output writes, so its totals need not equal the copy-loop counters.

To capture actual evidence on a Linux host with strace installed:

```bash
strace -c -e trace=read,write ./copy
strace -o strace-detailed.txt -e trace=read,write,openat,close ./copy
```

This appendix is an analytical reference only. It is not a substitute for a genuine strace capture, and it contains no fabricated timings or syscall totals.


---

# Verified WSL2 Practical Execution Evidence (28 December 2026)

The following practical run was completed on the student's HP laptop in Debian GNU/Linux 13 (trixie) under WSL2. The original tested C sources were preserved.

## Environment
- Debian GNU/Linux 13.5 (trixie)
- Kernel: Linux 6.18.33.2-microsoft-standard-WSL2, x86_64
- GCC 14.2.0
- glibc 2.41
- strace 6.13
- Input file: 10,001 bytes

## Source integrity and compilation
- `src/copy.c` SHA-256: `cb8e8047e8437be3afc8dbd7138906d584a7ae047de1add245c9f50a22cadb7c`
- `src/process.c` SHA-256: `f79a5e0d1c01b4a866ea2546b1923fe7ce36e046ac4b6af8eb000901be949531`
- Both compiled using `gcc -std=c11 -Wall -Wextra -O2`; both returned exit status 0.

## Task 6 – copy results
```text
buffer     1 bytes: 10001 read() calls
buffer   512 bytes:    20 read() calls
buffer  4096 bytes:     3 read() calls
```
The program counts successful data reads and excludes the final EOF read. All three output files were 10,001 bytes and byte-identical to the input (all `cmp` checks returned 0).

## Actual strace summary
Command: `strace -c -e trace=read,write ./copy`

Interactive terminal run:
```text
syscall  calls   errors
write    10027   0
read     10028   0
total    20055
```
A separate redirected run recorded 10,025 writes, 10,028 reads and 20,053 calls because stdout buffering combined the three printed lines into one write rather than three.

Detailed trace counts:
- `read`: 10,028 total = 10,024 successful copy-data reads + 3 EOF reads + 1 dynamic-loader read of the libc ELF header (832 bytes).
- `write`: 10,027 total = 10,024 file-data writes + 3 terminal output writes (39 bytes each).
- `openat`: 8; `close`: 8.
- Detailed trace: 20,072 lines including the final process-exit line.

## Task 7 – process output
```text
shell: running job 1
42
job 1 exit status 0
shell: running job 2
job 2 exit status 3
```
The parent `./process` exited with status 0.

## Evidence files
See the `evidence/` folder for environment details, raw summaries, syscall analysis and execution outputs. The full detailed trace and four terminal screenshots are retained in the downloaded evidence bundle supplied with the assignment.


## Appendix A – Verified Debian WSL2 Practical Evidence

The practical programs were compiled and executed on the student's HP laptop in Debian GNU/Linux 13.5 (trixie) under WSL2. Environment: Linux 6.18.33.2-microsoft-standard-WSL2 (x86_64), GCC 14.2.0, glibc 2.41, and strace 6.13.

Both original C files were SHA-256 checked and compiled with `gcc -std=c11 -Wall -Wextra -O2` without warnings or errors. The 10,001-byte input was copied using 1-, 512-, and 4096-byte buffers. The program reported 10,001, 20, and 3 successful data-read calls respectively. All output files were 10,001 bytes and byte-identical to the input.

Actual interactive TTY run of `strace -c -e trace=read,write ./copy`:

| System call | Calls | Errors | Time |
|---|---:|---:|---:|
| write | 10,027 | 0 | 0.711555 s |
| read | 10,028 | 0 | 0.645644 s |
| Total | 20,055 | 0 | 1.357199 s |

The detailed trace contained 20,072 lines: 8 openat calls, 8 close calls, 10,028 read calls, and 10,027 write calls. The read total consists of 10,024 successful copy-loop data reads, three EOF reads, and one 832-byte dynamic-loader read of the libc ELF header. The write total consists of 10,024 copied-data writes and three stdout writes. A redirected-output run produced 10,025 writes because stdout buffering combined the three lines into one write; the read count remained 10,028.

The process program printed 42 for job 1 (exit status 0); job 2 exited with status 3; the parent program exited with status 0.

See [the verified WSL2 evidence summary](evidence/ACTUAL_WSL2_RESULTS.md) for the environment, source hashes, exact results, and trace interpretation. The original raw bundle also contains the full detailed trace, command logs, output files, and four genuine terminal screenshots.
