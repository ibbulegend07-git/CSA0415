# Task 10 – Measure and Compare

Programs:
- `line_count.c`: counts newline characters using a configurable buffer.
- `getpid_loop.c`: calls `getpid()` one million times.
- `ordinary_loop.c`: calls an ordinary C function one million times.
- `fork_wait_1000.c`: creates and waits for 1,000 child processes.

Generate the reproducible test files and build the programs:

```bash
chmod +x generate_test_files.sh
./generate_test_files.sh
```

Build and run:

```bash
gcc -std=c11 -Wall -Wextra -O2 line_count.c -o line_count
gcc -std=c11 -Wall -Wextra -O2 getpid_loop.c -o getpid_loop
gcc -std=c11 -Wall -Wextra -O2 ordinary_loop.c -o ordinary_loop
gcc -std=c11 -Wall -Wextra -O2 fork_wait_1000.c -o fork_wait_1000
/usr/bin/time -f 'user=%U system=%S elapsed=%e' ./getpid_loop
/usr/bin/time -f 'user=%U system=%S elapsed=%e' ./ordinary_loop
/usr/bin/time -f 'user=%U system=%S elapsed=%e' ./fork_wait_1000
strace -c ./line_count sample.txt 4096
```

Measured timings and the limitation that `strace` was not installed in the execution environment are recorded in `answer.md`. The syscall-count table must be completed on a Linux machine with strace installed; no syscall counts are fabricated.