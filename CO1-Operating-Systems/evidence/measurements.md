# Execution measurements

**Environment:** Debian GNU/Linux 13 (trixie), Linux 6.18.64 x86_64, GCC 14.2.0, AMD EPYC 9V74, 5 CPUs visible. These are sandbox measurements, not the student's personal machine.

## Task 6 – 10,000-byte input

Compiled with: `gcc -std=c11 -Wall -Wextra -O2 src/copy.c -o copy`

```
buffer     1 bytes: 10001 read() calls
buffer   512 bytes:    21 read() calls
buffer  4096 bytes:     4 read() calls
```

The count includes the final read() returning EOF. Corresponding write() calls were 10,000, 20 and 3.

## Task 6 / Task 10 – 64 MiB copy benchmark

Three runs per buffer; median elapsed time:

| Buffer | read() calls | write() calls | Median |
|---|---:|---:|---:|
| 4 KiB | 16,385 | 16,384 | 0.042986 s |
| 64 KiB | 1,025 | 1,024 | 0.023841 s |
| 1 MiB | 65 | 64 | 0.016385 s |

The source file was page-cached. This is not a cold-disk benchmark.

## Task 7 – process output

```
shell: running job 1
42
job 1 exit status 0
shell: running job 2
job 2 exit status 3
```

The separate fork/stdio demonstration redirected output to a file and produced the pending line twice because both the child calling exit(3) and the parent flushed their copies of the pre-fork stdio buffer.

## Task 10 – 1,000 processes vs 1,000 threads

Five runs; creation plus wait/join interval:

| Workload | Median | Range |
|---|---:|---:|
| 1,000 processes | 0.061767 s | 0.042581–0.235695 s |
| 1,000 threads | 0.049574 s | 0.028945–0.101714 s |

Whole benchmark maximum RSS ranged from 8,448 to 8,704 KiB (median 8,576 KiB). This is the benchmark command's peak RSS, not the sum of all child-process memory.

## Limitations

- strace was not installed in the sandbox; package indexes were unavailable during installation, so no strace output is claimed. Run `strace -c -e read,write ./copy` on a host with strace installed.
- Results vary with shared-host scheduling and cache state. Re-run on the target Linux host if local execution is required by the instructor.
