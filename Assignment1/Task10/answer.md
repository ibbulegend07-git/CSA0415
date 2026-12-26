# Task 10 – Measure and Compare

## Test environment

Programs were compiled and run in Debian GNU/Linux 13 (trixie), x86-64, kernel 6.18.64, using GCC 14.2.0 and `-std=c11 -Wall -Wextra -O2`.

## 1. Line-count program and buffer size

Generated files of 4 KiB, 64 KiB and 1 MiB were tested with buffers of 8, 64 and 4,096 bytes. Counts were identical for each buffer:

| File size | Buffer | Lines counted |
|---:|---:|---:|
| 4 KiB | 8 B | 117 |
| 4 KiB | 64 B | 117 |
| 4 KiB | 4,096 B | 117 |
| 64 KiB | 8 B | 1,872 |
| 64 KiB | 64 B | 1,872 |
| 64 KiB | 4,096 B | 1,872 |
| 1 MiB | 8 B | 29,959 |
| 1 MiB | 64 B | 29,959 |
| 1 MiB | 4,096 B | 29,959 |

**strace limitation:** `strace` was not installed, so an actual `strace -c` summary could not be collected. Calls to C library `fread` are not the same as kernel `read` calls because stdio may buffer data. No syscall counts are claimed. To collect the required evidence on a Linux machine with strace installed, run:

```bash
for f in 4k.txt 64k.txt 1m.txt; do
  for b in 8 64 4096; do strace -c ./line_count "$f" "$b"; done
done
```

Expected trend: larger buffers generally reduce read operations, but exact syscall counts depend on stdio buffering and the kernel.

## 2. One million getpid calls versus ordinary function calls

Timed separately with `/usr/bin/time`:

| Program | Calls | User time | System time | Elapsed |
|---|---:|---:|---:|---:|
| getpid_loop | 1,000,000 | 0.02 s | 0.06 s | 0.08 s |
| ordinary_loop | 1,000,000 | 0.00 s | 0.00 s | 0.00 s |

The ordinary function runs in user space and does not require a kernel transition. The getpid loop spent measurable time in system mode in this run. These short timings are subject to scheduler noise, timer resolution, CPU frequency and system load.

## 3. Creating 1,000 processes

The fork-and-wait program created 1,000 child processes and waited for each one. It reported zero failures.

| User time | System time | Elapsed |
|---:|---:|---:|
| 0.08 s | 0.09 s | 0.17 s |

Process creation and waiting require kernel work and scheduling. This is one measurement in this environment, not a guaranteed metro-system performance figure.

## 4. vDSO alternative

The vDSO maps selected kernel-provided routines into a process so some operations can complete without a normal system-call transition. Common Linux examples include `clock_gettime()`, `gettimeofday()` and `time()` on supported architectures/configurations.

The assignment's proposed vDSO version of `getpid()` is hypothetical: Linux does not generally provide `getpid()` as a vDSO service. Therefore this measured getpid loop is not a vDSO benchmark. If a PID lookup were supplied by a vDSO, it could avoid repeated kernel entries. Operations needing kernel-side state changes, such as creating a process, opening a file or waiting for a child, cannot be replaced by a read-only vDSO lookup.

## 5. Evaluation

The ordinary function loop had negligible measured system time, while getpid and fork/wait required kernel work. Larger read buffers preserved the correct line count while reducing application-level read requests. The required kernel syscall counts remain unverified because strace was unavailable. Complete that evidence on a Linux host with strace before treating Task 10 as fully evidenced.