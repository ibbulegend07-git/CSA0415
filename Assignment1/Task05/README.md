# Task 5 – Examine System Calls

Compile:
```bash
gcc -std=c11 -Wall -Wextra -O2 task5.c -o task5
```

Run:
```bash
./task5 64
./task5 8
./task5 4096
```

The program writes a five-line, 69-byte train-event log, then counts bytes and newline characters using direct `read()` calls. On the recorded run, read-call totals (including the final EOF read) were 3 for a 64-byte buffer, 10 for an 8-byte buffer, and 2 for a 4096-byte buffer. The larger buffer needs fewer reads. The syscall explanation, categories, parameter-passing methods and stdio-buffering comparison are in the report.

Environment: Debian GNU/Linux 13 (trixie), x86-64, Linux 6.18.64, GCC 14.2.0. `strace` was unavailable in this environment; no strace capture is claimed.