# strace Analysis – Illustrative Reference (Not an Executed Trace)

## Status

The available Debian sandbox did not have `strace` installed, and package installation could not reach the Debian package repositories. Therefore, this file does **not** contain captured strace output, measured syscall totals, or timing values. It explains the expected program-level pattern so the result can be interpreted correctly when a real trace is collected.

## Command for a real capture

```bash
strace -c -e trace=read,write ./copy
```

For a detailed trace:

```bash
strace -o strace-detailed.txt -e trace=read,write,openat,close ./copy
```

## Expected calls made by the copy loop

For a 10,000-byte input file, the program uses three buffer sizes. The read counter deliberately includes the final `read()` that returns EOF.

| Buffer size | Data reads | EOF reads | Expected data writes* |
|---:|---:|---:|---:|
| 1 byte | 10,000 | 1 | 10,000 |
| 512 bytes | 20 | 1 | 20 |
| 4096 bytes | 3 | 1 | 3 |

*The write counts assume each write completes its requested chunk in one call. A short write or interrupted call can change the actual count.

## Why strace totals can differ

- The program-level counts describe the copy loop only.
- A whole-process strace summary may also include reads performed during dynamic-loader or C-runtime startup.
- Writes may include terminal output as well as copied file data.
- The `-c` summary aggregates calls for the complete process, not just one loop iteration.
- Time and average-time columns depend on the host CPU, kernel, filesystem cache and system load.

## Evidence statement

This is an analytical reference, not a substitute for an actual trace. No simulated totals are presented as measured results. To complete the practical evidence, run the command on a Linux system with strace installed and save the unedited terminal output.
