# Execution Evidence – To Be Completed

Run the programs on your own Linux machine and add genuine screenshots/output here.

## Record the environment

- Linux distribution and version:
- Kernel: `uname -r`
- CPU: `lscpu`
- GCC: `gcc --version`

## Task 6

1. Compile `src/copy.c`.
2. Create the 10,001-byte input: `dd if=/dev/zero of=input.bin bs=10001 count=1`.
3. Run the program and capture its output.
4. Run `strace -c -e read ./copy` if strace is installed.
5. Record the program's per-copy read counts and explain any extra runtime/loader reads shown by strace.

## Task 10

- Run each benchmark at least three times.
- Record the actual elapsed time and peak memory.
- Report the median.
- Record the exact command, host details and background conditions.
- Compare 1,000 process creations with 1,000 thread creations using the assignment's specified method.

Do not invent timings, compiler versions, screenshots or test results. Add only evidence from your own execution.
