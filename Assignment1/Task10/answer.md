# Task 10 – Measure and Compare

## Test environment and method

Programs were compiled and run in Debian GNU/Linux 13 (trixie), x86-64, Linux kernel 6.18.64, using GCC 14.2.0 and `-std=c11 -Wall -Wextra -O2`.

The line-count program uses POSIX `read()` directly. A ptrace-based syscall-entry counter was used because `strace` was not installed and the package manager could not retrieve it. Counts include startup and library-loading system calls, not only `read()`. They are not `strace -c` results.

## 1. Line-count program: file size and buffer size

| File size | Buffer | Lines counted | Total syscall entries |
|---:|---:|---:|---:|
| 4 KiB | 8 B | 117 | 550 |
| 4 KiB | 64 B | 117 | 102 |
| 4 KiB | 4,096 B | 117 | 39 |
| 64 KiB | 8 B | 1,872 | 8,230 |
| 64 KiB | 64 B | 1,872 | 1,062 |
| 64 KiB | 4,096 B | 1,872 | 54 |
| 1 MiB | 8 B | 29,959 | 131,110 |
| 1 MiB | 64 B | 29,959 | 16,422 |
| 1 MiB | 4,096 B | 29,959 | 294 |

All line counts were correct. Increasing the buffer sharply reduced syscall entries because fewer read() calls were needed. The totals include process startup and termination calls. Exact `strace -c` output could not be collected.

## 2. One million getpid calls versus an ordinary function

Five runs were measured using `/usr/bin/time`; the table reports the median:

| Program | Calls | User time | System time | Elapsed |
|---|---:|---:|---:|---:|
| getpid_loop | 1,000,000 | 0.01 s | 0.04 s | 0.06 s |
| ordinary_loop | 1,000,000 | 0.00 s | 0.00 s | 0.00 s |

The ordinary function runs in user space and does not need a kernel transition. The getpid loop spent measurable time in system mode. The ordinary-loop duration is below the time command's 0.01-second display resolution.

## 3. Creating 1,000 processes

Five runs of the fork-and-wait program were measured. The median was:

| Children | Failures | User time | System time | Elapsed |
|---:|---:|---:|---:|---:|
| 1,000 | 0 | 0.06 s | 0.06 s | 0.11 s |

Each run created 1,000 children and waited for them. Process creation and waiting require kernel work and scheduling; elapsed time varies with system load.

## 4. vDSO alternative

The vDSO maps selected kernel-provided routines into a process so supported operations can complete without a normal system-call transition. Common Linux examples include `clock_gettime()`, `gettimeofday()` and `time()`, depending on architecture and configuration.

The assignment's proposed vDSO version of `getpid()` is hypothetical: Linux does not generally provide `getpid()` as a vDSO service. The measured getpid loop is a normal system-call test, not a vDSO benchmark. Operations such as `fork()`, `open()` and `waitpid()` require kernel-side work and cannot be replaced by a read-only vDSO lookup.

## 5. Evaluation

The ordinary function loop had negligible measured system time, while getpid and fork/wait required kernel work. Increasing the read buffer reduced syscall entries while preserving correct line counts. The measurements support the expected cost of repeated kernel transitions and small I/O buffers. The syscall totals came from the included ptrace counter, not strace; the exact requested `strace -c` report remains outstanding.
