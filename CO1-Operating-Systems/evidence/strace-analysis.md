# Verified strace analysis – Debian 13 WSL2

**Date:** 28 December 2026  
**Host:** HP laptop, Debian GNU/Linux 13.5 (trixie), WSL2  
**Kernel:** 6.18.33.2-microsoft-standard-WSL2 (x86_64)  
**GCC:** 14.2.0  
**strace:** 6.13  
**Input:** 10,001 bytes

## Program output

```text
buffer     1 bytes: 10001 read() calls
buffer   512 bytes:    20 read() calls
buffer  4096 bytes:     3 read() calls
```

The program increments its counter only after a successful non-zero read. It excludes the final EOF read for each buffer size.

## strace summary

Command: `strace -c -e trace=read,write ./copy`

Interactive terminal run:
- `read`: 10,028 calls, 0 errors
- `write`: 10,027 calls, 0 errors
- Total: 20,055 calls

Separate redirected run:
- `read`: 10,028 calls
- `write`: 10,025 calls
- Total: 20,053 calls

The write count changes because stdout is line-buffered on a terminal (three 39-byte writes) and block-buffered when redirected (the three lines are combined).

## Detailed trace breakdown

- 10,024 successful data reads (10,001 + 20 + 3)
- 3 EOF reads returning 0
- 1 dynamic-loader read of 832 bytes from libc's ELF header
- Total reads: 10,028
- 10,024 file-data writes + 3 stdout writes = 10,027 total writes
- `openat`: 8; `close`: 8
- Detailed trace: 20,072 lines including final process-exit line

## Verification

The three copied files were each 10,001 bytes and byte-identical to the input; all `cmp` checks exited 0. Both C programs compiled with `-std=c11 -Wall -Wextra -O2` and exited successfully.

The complete raw trace, terminal screenshots, source files, binaries and captured outputs are retained in the evidence ZIP supplied with the assignment.
