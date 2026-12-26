# Task 10 – Measure and Compare

## Source files
- `line_count.c` – counts newline characters using POSIX `read()` and a configurable buffer.
- `getpid_loop.c` – calls `getpid()` one million times.
- `ordinary_loop.c` – calls an ordinary C function one million times.
- `fork_wait_1000.c` – creates and waits for 1,000 child processes.
- `syscall_count.c` – ptrace-based syscall-entry counter used because strace was unavailable.
- `make_test_files.py` – regenerates the three measured test files (4 KiB, 64 KiB and 1 MiB).
- `results.txt` – measured results from the Linux environment.
- `terminal_output.txt` – captured terminal output from the compiled programs.

## Build

```bash
gcc -std=c11 -Wall -Wextra -O2 line_count.c -o line_count
gcc -std=c11 -Wall -Wextra -O2 getpid_loop.c -o getpid_loop
gcc -std=c11 -Wall -Wextra -O2 ordinary_loop.c -o ordinary_loop
gcc -std=c11 -Wall -Wextra -O2 fork_wait_1000.c -o fork_wait_1000
gcc -std=c11 -Wall -Wextra -O2 syscall_count.c -o syscall_count
```

## Run

```bash
python3 make_test_files.py
./syscall_count ./line_count 1m.txt 4096
/usr/bin/time -f 'user=%U system=%S elapsed=%e' ./getpid_loop
/usr/bin/time -f 'user=%U system=%S elapsed=%e' ./ordinary_loop
/usr/bin/time -f 'user=%U system=%S elapsed=%e' ./fork_wait_1000
```

Measured tables are in `answer.md` and `results.txt`. The syscall totals are from the included ptrace counter, not `strace -c`. The exact strace report remains outstanding because strace could not be installed in the execution environment.