# Actual strace Analysis – Debian WSL2

## Execution environment
Genuine capture on the student's HP laptop: Debian GNU/Linux 13.5 (trixie), WSL2 kernel 6.18.33.2-microsoft-standard-WSL2, GCC 14.2.0, glibc 2.41, strace 6.13.

## Test input and program output
A 10,001-byte `input.bin` was created and verified. The original `copy.c` source was preserved (SHA-256: `cb8e8047e8437be3afc8dbd7138906d584a7ae047de1add245c9f50a22cadb7c`).

```text
buffer     1 bytes: 10001 read() calls
buffer   512 bytes:    20 read() calls
buffer  4096 bytes:     3 read() calls
```

All three output files were 10,001 bytes and byte-identical to the input (cmp exit status 0).

## Actual interactive TTY strace summary
Command: `strace -c -e trace=read,write ./copy`

| System call | Calls | Errors | Time (sample PTY run) |
|---|---:|---:|---:|
| write | 10,027 | 0 | 0.711555 s |
| read | 10,028 | 0 | 0.645644 s |
| **Total** | **20,055** | **0** | **1.357199 s** |

A separate live terminal screenshot run recorded 10,027 writes and 10,028 reads (20,055 total; 1.390432 s). With stdout redirected, the run recorded 10,025 writes and 10,028 reads because stdout buffering combined the three output lines into one write.

## Detailed trace breakdown
The detailed trace contained 20,072 lines (20,071 syscall lines and the final process-exit line).

- `openat`: 8 calls (2 dynamic-loader opens + 6 program opens)
- `close`: 8 calls (2 loader closes + 6 program closes)
- `read`: 10,028 calls = 10,024 successful data reads + 3 EOF reads + 1 loader read of the libc ELF header (832 bytes)
- `write`: 10,027 calls = 10,024 copied-data writes + 3 line-buffered stdout writes

The program reports 10,024 data reads in total (10,001 + 20 + 3). strace reports four additional reads: three EOF-detection calls returning 0 and one 832-byte dynamic-loader read before main().

## Process program
`./process` ran successfully. Job 1 printed `42` and exited with status 0. Job 2 exited with status 3. The parent process exited with status 0.

## Evidence
The original evidence bundle contains the full 20,072-line trace, raw summaries, compiler and environment logs, source hashes, output files, and four genuine terminal screenshots. The text evidence summary is committed in `evidence/ACTUAL_WSL2_RESULTS.md`.
