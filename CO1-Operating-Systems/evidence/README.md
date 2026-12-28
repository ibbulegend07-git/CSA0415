# Execution Evidence

Verified sandbox measurements are in [measurements.md](measurements.md).

## Environment used

- Debian GNU/Linux 13 (trixie)
- Linux 6.18.64, x86_64
- GCC 14.2.0
- AMD EPYC 9V74; 5 CPUs visible

These details describe the available execution sandbox, not the student's personal computer.

## Completed in the sandbox

- Task 6 program compiled and executed; the 10,000-byte input produced the expected 10,001 / 21 / 4 read-call counts.
- Task 7 process program compiled and executed; output matched the expected job results.
- Fork/stdio duplicate-buffer behaviour was compiled and demonstrated.
- Task 10 process/thread benchmark completed five runs; medians and ranges are recorded in measurements.md.
- 64 MiB copy timing was measured for 4 KiB, 64 KiB and 1 MiB buffers.

## Still outstanding

- strace output: strace was not installed and package indexes were unavailable. Run `strace -c -e read,write ./copy` on a Linux machine with strace installed.
- Add personal-machine screenshots if required by the instructor.
- Re-run measurements on the student's own Linux machine if faculty requires individual local execution.

No timings, screenshots or strace counts have been fabricated.
