# Task07

Completed fork(), execlp() and waitpid() program. Verified expected output: job 1 prints 42/status 0; job 2/status 3. A separate fork-buffer test confirmed that exit() in the child flushes its inherited stdio buffer, duplicating a pending line when stdout is redirected. See src/process.c, src/flush_demo.c and evidence/measurements.txt.

Full discussion: [CO1 report](../CO1-Operating-Systems/REPORT.md).
