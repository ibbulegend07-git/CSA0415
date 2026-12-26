# Task 6 – Process Control System Calls

Compile:
```bash
gcc -std=c11 -Wall -Wextra -O2 task6.c -o task6
```

Run:
```bash
./task6
```

Expected and observed output:
```text
job A: exited with status 0
job B: exited with status 7
job C: killed by signal 9
```

The program uses `fork()`, `exec()`, `waitpid()` and the `WIFEXITED`, `WEXITSTATUS`, `WIFSIGNALED` and `WTERMSIG` macros. It also flushes stdout before fork to prevent duplicated buffered output. The report explains shell execution, zombie/orphan processes, posix_spawn, threads, copy-on-write and isolation.

Environment: Debian GNU/Linux 13 (trixie), x86-64, Linux 6.18.64, GCC 14.2.0.