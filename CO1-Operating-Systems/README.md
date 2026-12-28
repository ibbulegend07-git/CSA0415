# CO1 – Operating Systems Assignment

**Student:** Mohammed Ibrahim F  
**Register Number:** 1911260134  
**Course:** CSA04 – Operating Systems  
**Assignment:** CO1 – Smart Hospital OS Design

## Contents

- `Task01/` through `Task12/` – individual task folders with summaries and task evidence where available.
- [Task 6 folder](Task06/) – source, expected output and buffer timing.
- [Task 7 folder](Task07/) – process program, output and fork/stdio demonstration.
- [Task 10 folder](Task10/) – process/thread benchmark and measured results.

- [Complete written report](REPORT.md)
- [Task 6 – read() / write() source](src/copy.c)
- [Task 7 – fork() / execlp() / waitpid() source](src/process.c)
- [Task 7 – fork/stdio flush demonstration](src/flush_demo.c)
- [Task 10 – process/thread benchmark](src/proc_thread_bench.c)
- [Execution evidence](evidence/README.md)
- [strace analysis (illustrative, not an executed trace)](STRACE_ANALYSIS.md)

## Linux environment used for the recorded sandbox tests

- Debian GNU/Linux 13 (trixie)
- Linux 6.18.64, x86_64
- GCC 14.2.0
- AMD EPYC 9V74; 5 CPUs visible to the process

These are the actual details of the available execution sandbox, not the student's personal laptop.

## Task 6 – compile and run

```bash
gcc -std=c11 -Wall -Wextra -O2 src/copy.c -o copy
dd if=/dev/zero of=input.bin bs=10000 count=1
./copy
```

Verified output:
```
buffer     1 bytes: 10001 read() calls
buffer   512 bytes:    21 read() calls
buffer  4096 bytes:     4 read() calls
```

The counter includes the final read() that returns EOF, matching the assignment's expected output. The input is 10,000 bytes.

## Task 7 – compile and run

```bash
gcc -std=c11 -Wall -Wextra -O2 src/process.c -o process
./process
```

The observed output matches the assignment: job 1 prints 42 and exits with status 0; job 2 exits with status 3.

## Task 10 – process/thread benchmark

```bash
gcc -std=c11 -Wall -Wextra -O2 -pthread src/proc_thread_bench.c -o proc_thread_bench
./proc_thread_bench
```

Five runs were recorded. Median creation-plus-wait/join time: 0.061767 s for 1,000 processes and 0.049574 s for 1,000 threads. See `evidence/measurements.txt`.

## Evidence still outstanding

- `strace -c -e read,write ./copy` output: strace was not installed in the sandbox and package indexes were unavailable, so no strace result is claimed.
- Screenshots from the student's own Linux machine, if specifically required by the instructor.
- The assignment sheet specifies the repository name `CSA04-1911260134-Assignment1`. This work is currently in the existing subject repository `CSA0415`; confirm with faculty or rename/create the required repository before final submission.

The original Smart Metro Rail assignment in `Assignment1/` was not changed.


## Verified practical evidence
Debian 13 WSL2 execution completed on 28 December 2026. GCC 14.2.0 and strace 6.13 were used. See `REPORT.md` and the `evidence/` folder for the measured copy counts, syscall summary, source hashes and process exit statuses. The full detailed trace and terminal screenshots are included in the submitted evidence bundle.
