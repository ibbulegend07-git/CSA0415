#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    printf("shell: running job 2\\n"); /* intentionally not flushed */
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }
    if (pid == 0) exit(3); /* exit() flushes the child's inherited stdio buffer */
    int status;
    if (waitpid(pid, &status, 0) < 0) { perror("waitpid"); return 1; }
    return 0; /* parent flushes its own copy at normal exit */
}
