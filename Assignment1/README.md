# CSA04 – Operating Systems
## Assignment 1 – Smart Metro Rail Network

**Name:** Mohammed Ibrahim F  
**Register Number:** 1911260134  
**Course:** CSA04 – Operating Systems  
**Assignment repository:** https://github.com/ibbulegend07-git/CSA0415/tree/main/Assignment1

### Assignment Tasks
- Task 01 – Requirements of Computing Environments
- Task 02 – Types of Operating Systems
- Task 03 – Operating-System Structures
- Task 04 – Operating-System Services
- Task 05 – System Calls
- Task 06 – Process Control System Calls
- Task 07 – System Design and Implementation
- Task 08 – CPU States and Protection
- Task 09 – Memory Hierarchy and I/O
- Task 10 – Measurement and Comparison
- Task 11 – Operating-System Recommendation
- Task 12 – Design Challenge

### Verified execution environment
- Compiler: GCC 14.2.0 (Debian 14.2.0-19)
- Operating system: Debian GNU/Linux 13 (trixie), x86-64
- Kernel: Linux 6.18.64
- Compiler flags used: `-std=c11 -Wall -Wextra -O2`
- Note: `strace` was not installed in the available environment. Task 10 records this limitation and does not invent syscall counts.

### Folder Structure
Each task folder contains its answer and, where applicable, source code, build instructions and observed outputs. Task 10 includes a measurement note identifying the missing strace evidence.

### Compilation and Execution
Run the exact commands in each task's README. For example, Task 9:

```bash
cd Assignment1/Task09
gcc -std=c11 -Wall -Wextra -O2 avg_access.c -o avg_access
./avg_access
```

Task 10 source programs and commands are documented in `Task10/README.md`.
