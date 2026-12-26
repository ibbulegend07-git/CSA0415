#define _GNU_SOURCE
#include <sys/ptrace.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc, char **argv)
{
    if (argc < 2) { fprintf(stderr, "usage: %s PROGRAM [ARGS...]\n", argv[0]); return 2; }
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }
    if (pid == 0) {
        if (ptrace(PTRACE_TRACEME, 0, 0, 0) < 0) { perror("PTRACE_TRACEME"); _exit(1); }
        raise(SIGSTOP);
        execvp(argv[1], &argv[1]);
        perror("execvp"); _exit(127);
    }
    int status;
    if (waitpid(pid, &status, 0) < 0) { perror("waitpid"); return 1; }
    if (ptrace(PTRACE_SETOPTIONS, pid, 0, PTRACE_O_TRACESYSGOOD) < 0) { perror("PTRACE_SETOPTIONS"); return 1; }
    unsigned long long entries = 0;
    int entering = 1;
    while (1) {
        if (ptrace(PTRACE_SYSCALL, pid, 0, 0) < 0) { if (errno == ESRCH) break; perror("PTRACE_SYSCALL"); return 1; }
        if (waitpid(pid, &status, 0) < 0) { if (errno == EINTR) continue; perror("waitpid"); return 1; }
        if (WIFEXITED(status) || WIFSIGNALED(status)) break;
        if (WIFSTOPPED(status) && WSTOPSIG(status) == (SIGTRAP | 0x80)) {
            if (entering) ++entries;
            entering = !entering;
        }
    }
    printf("syscall_entries=%llu\n", entries);
    return 0;
}