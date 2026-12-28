# Task 10 measurements

Environment: Debian 13, Linux 6.18.64 x86_64, GCC 14.2.0, AMD EPYC 9V74, 5 CPUs visible.

Five runs of 1,000 process and thread creations:

| Workload | Median | Range |
|---|---:|---:|
| 1,000 processes (fork + wait) | 0.061767 s | 0.042581–0.235695 s |
| 1,000 threads (pthread_create + join) | 0.049574 s | 0.028945–0.101714 s |

Both workloads completed all 1,000 creations in all recorded runs. Shared-host scheduling varied substantially; these figures are environment-specific, not universal benchmarks.

The benchmark command's whole-program maximum RSS ranged from 8,448 to 8,704 KiB (median 8,576 KiB). This is not the sum of child-process memory.

strace was unavailable in the sandbox; no strace output is claimed.
