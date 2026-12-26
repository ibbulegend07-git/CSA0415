#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
int main(void)
{
    int failures = 0;
    for (int i = 0; i < 1000; i++) {
        pid_t pid = fork();
        if (pid < 0) { perror("fork"); failures++; continue; }
        if (pid == 0) _exit(0);
        int status = 0;
        while (waitpid(pid, &status, 0) < 0) {
            if (errno != EINTR) { perror("waitpid"); failures++; break; }
        }
        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) failures++;
    }
    printf("created and waited for 1000 children; failures=%d\n", failures);
    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}