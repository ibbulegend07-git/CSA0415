# CO1 – Operating Systems Assignment

**Student:** Mohammed Ibrahim F  
**Register Number:** 1911260134  
**Programme:** B.E. Computer Science and Engineering (CSE Core)  
**Institution:** Saveetha Institute of Medical and Technical Sciences (SIMATS)  
**Course:** CSA04 – Operating Systems  
**Assignment:** CO1 – Individual Assignment  
**Topic:** Evaluate and Justify the Operating-System Design of a Smart Hospital

## Assignment contents

- [Full written report](REPORT.md)
- [Task 6 – read() and write() program](src/copy.c)
- [Task 7 – fork(), execlp() and waitpid() program](src/process.c)
- [Execution evidence checklist](evidence/README.md)

## Compile and run

Requirements: a POSIX-compatible Linux environment and GCC.

### Task 6 – file copy and read-call count

```bash
gcc -std=c11 -Wall -Wextra -O2 src/copy.c -o copy
dd if=/dev/zero of=input.bin bs=10001 count=1
./copy
```

Expected program counters for a 10,001-byte input:
- 1-byte buffer: 10,001 read() calls
- 512-byte buffer: 21 read() calls
- 4096-byte buffer: 4 read() calls

Optional system-call trace:
```bash
strace -c -e read ./copy
```

Note: strace can include loader/runtime reads in addition to the copy loop. Compare its total with the program's own per-copy counter.

### Task 7 – process creation and execution

```bash
gcc -std=c11 -Wall -Wextra -O2 src/process.c -o process
./process
```

Expected behaviour: the first child runs `echo 42` and exits with status 0; the second child runs `exit 3` and exits with status 3.

## Evidence status

The source programs and report are provided. Execution screenshots, host/compiler details, strace output, and timing measurements must be added after running the programs on the student's own Linux machine. No timings or screenshots are claimed here.

## Repository structure

This folder is separate from the existing Smart Metro Rail assignment in `Assignment1/`; that earlier work is left unchanged.
