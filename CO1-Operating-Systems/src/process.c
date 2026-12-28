#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static int run_job(int job, const char *command, char *const args[]) {
    printf("shell: running job %d\n", job);
    fflush(stdout);

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return -1;
    }

    if (pid == 0) {
        execlp(command, command, args[1], args[2], (char *)NULL);
        perror("execlp");
        _exit(127);
    }

    int status;
    if (waitpid(pid, &status, 0) < 0) {
        perror("waitpid");
        return -1;
    }

    if (WIFEXITED(status))
        printf("job %d exit status %d\n", job, WEXITSTATUS(status));
    else
        printf("job %d ended abnormally\n", job);

    return 0;
}

int main(void) {
    char *args1[] = {"sh", "-c", "echo 42", NULL};
    char *args2[] = {"sh", "-c", "exit 3", NULL};

    if (run_job(1, "sh", args1) != 0) return 1;
    if (run_job(2, "sh", args2) != 0) return 1;
    return 0;
}
