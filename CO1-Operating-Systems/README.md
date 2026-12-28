# CO1 – Operating Systems Assignment

**Student:** Mohammed Ibrahim F  
**Register Number:** 1911260134  
**Course:** CSA04 – Operating Systems  
**Assignment:** CO1 – Smart Hospital OS Design

## Contents
- `Task01/` through `Task12/` – individual task folders.
- [Complete written report](REPORT.md)
- [Task 6 – read() / write() source](src/copy.c)
- [Task 7 – fork() / execlp() / waitpid() source](src/process.c)
- [Task 10 – process/thread benchmark](Task10/)
- [Verified WSL2 practical evidence](evidence/ACTUAL_WSL2_RESULTS.md)
- [Actual strace analysis](STRACE_ANALYSIS.md)

## Verified practical execution environment
The practical evidence in `evidence/ACTUAL_WSL2_RESULTS.md` was collected on the student's HP laptop in Debian GNU/Linux 13.5 (trixie) under WSL2, not in the shared sandbox.

- Kernel: Linux 6.18.33.2-microsoft-standard-WSL2 (x86_64)
- GCC: 14.2.0
- glibc: 2.41
- strace: 6.13
- Input file: 10,001 bytes

The original source files were SHA-256 checked before compilation. Both compiled with `-std=c11 -Wall -Wextra -O2` without errors or warnings. The copied output files were verified byte-identical to the input.

See the evidence summary for the actual syscall totals, process exit statuses, and trace interpretation.
