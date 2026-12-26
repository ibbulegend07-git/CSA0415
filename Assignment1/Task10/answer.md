# Task 10 – Measure and Compare

## Test environment and method

All programs were compiled and run in this Linux environment:

- Debian GNU/Linux 13 (trixie), x86-64
- Kernel: Linux 6.18.64
- GCC: 14.2.0 (Debian 14.2.0-19)
- Flags: `-std=c11 -Wall -Wextra -O2`

The line-count program uses the POSIX `read()` system call directly so that changing its buffer size changes the number of kernel read operations.

## 1. Line-count program: file size and buffer size

Each file was generated locally and counted with three buffer sizes. All line counts were correct. A small ptrace-based syscall-entry counter was used because `strace` was not installed and the package manager could not retrieve it. It counts all system-call entries made by the traced program, including loader and setup calls, so these are total syscall counts, not just read() calls.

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

The count includes process startup and library-loading system calls. The trend is clear: increasing the buffer size sharply reduces total syscall entries because fewer read() operations are needed. The actual `strace -c` output is unavailable; these values are measured using the included ptrace counter and must not be labelled as strace output.

Run the included counter:

```bash
gcc -std=c11 -Wall -Wextra -O2 syscall_count.c -o syscall_count
./syscall_count ./line_count 1m.txt 4096
```

## 2. One million getpid calls versus an ordinary function

Five runs were measured using `/usr/bin/time`. The table reports the median of the five displayed samples.

| Program | Calls | User time | System time | Elapsed |
|---|---:|---:|---:|---:|
| getpid_loop | 1,000,000 | 0.02 s | 0.04 s | 0.07 s |
| ordinary_loop | 1,000,000 | 0.00 s | 0.00 s | 0.00 s |

The ordinary function runs in user space and does not need a kernel transition. The getpid loop spent measurable time in system mode. The short ordinary-function run is below the time command's 0.01-second display resolution.

The ptrace counter reported 1,000,035 syscall entries for getpid_loop and 35 for ordinary_loop. The additional 35 entries are startup and termination activity; the difference of one million entries matches the million getpid calls.

## 3. Creating 1,000 processes

Five runs of the fork-and-wait program were measured. The table shows the median:

| Children | Failures | User time | System time | Elapsed |
|---:|---:|---:|---:|---:|
| 1,000 | 0 | 0.07 s | 0.06 s | 0.13 s |

Each run created 1,000 children and waited for them. Process creation and waiting require kernel work and scheduling. The elapsed time varies with scheduler activity and system load.

## 4. vDSO alternative

The vDSO maps selected kernel-provided routines into a process so supported operations can complete without a normal system-call transition. Common Linux examples include `clock_gettime()`, `gettimeofday()` and `time()`, depending on architecture and configuration.

The assignment's proposed vDSO version of `getpid()` is hypothetical: Linux does not generally provide `getpid()` as a vDSO service. The measured getpid loop is therefore a normal system-call test, not a vDSO benchmark. If a PID lookup were supplied through a vDSO, it could avoid repeated kernel entries. Operations that require kernel-side state changes, such as `fork()`, `open()` or `waitpid()`, cannot be replaced by a read-only vDSO lookup.

## 5. Evaluation

The ordinary function loop had negligible measured system time, while getpid and fork/wait required kernel work. Increasing the read buffer reduced syscall entries while preserving the correct line count. These results support the expected cost of repeated kernel transitions and small I/O buffers. The provided syscall counts come from the included ptrace counter, not strace; the exact requested `strace -c` report could not be collected in this environment.