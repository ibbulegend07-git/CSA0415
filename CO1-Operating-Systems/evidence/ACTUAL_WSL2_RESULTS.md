# Verified WSL2 Practical Results

Collected on the student's HP laptop in Debian GNU/Linux 13.5 (trixie) under WSL2 on 2026-12-28.

## Environment
- Kernel: Linux 6.18.33.2-microsoft-standard-WSL2 (x86_64)
- GCC: 14.2.0
- glibc: 2.41
- strace: 6.13
- Input: 10,001 bytes

## Source integrity and compilation
- copy.c SHA-256: cb8e8047e8437be3afc8dbd7138906d584a7ae047de1add245c9f50a22cadb7c
- process.c SHA-256: f79a5e0d1c01b4a866ea2546b1923fe7ce36e046ac4b6af8eb000901be949531
- Both compiled with gcc -std=c11 -Wall -Wextra -O2; both returned exit status 0, with no warnings or errors.

## Copy program
- 1-byte buffer: 10,001 data-read calls
- 512-byte buffer: 20 data-read calls
- 4096-byte buffer: 3 data-read calls
- All three output files were 10,001 bytes and byte-identical to input.bin (cmp exit status 0).

## Actual strace -c (interactive PTY run)
| Syscall | Calls | Errors | Time |
|---|---:|---:|---:|
| write | 10,027 | 0 | 0.711555 s |
| read | 10,028 | 0 | 0.645644 s |
| Total | 20,055 | 0 | 1.357199 s |

A separate terminal screenshot run also recorded 10,027 writes and 10,028 reads (20,055 total; 1.390432 s). Redirected stdout produced 10,025 writes due to block buffering; reads remained 10,028.

## Detailed trace
20,072 lines total (20,071 syscall lines plus process exit).
- openat: 8
- close: 8
- read: 10,028 = 10,024 data reads + 3 EOF reads + 1 dynamic-loader read (832-byte libc ELF header)
- write: 10,027 = 10,024 file-data writes + 3 stdout writes
The program-level counter excludes EOF reads. Therefore strace's read total is four higher: three EOF reads plus one loader read.

## Process program
Job 1 printed 42 and exited 0. Job 2 exited 3. Parent ./process exited 0.

The supplied raw evidence bundle contains the full detailed trace, command outputs, input/output binaries, and four genuine terminal screenshots.
