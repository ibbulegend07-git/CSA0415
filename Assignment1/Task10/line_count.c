#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(int argc, char **argv)
{
    if (argc != 3) { fprintf(stderr, "Usage: %s FILE BUFFER_SIZE\n", argv[0]); return 2; }
    char *end = NULL; unsigned long size = strtoul(argv[2], &end, 10);
    if (*argv[2] == '\0' || *end != '\0' || size == 0) { fprintf(stderr, "Invalid buffer size\n"); return 2; }
    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) { perror("open"); return 1; }
    char *buffer = malloc(size);
    if (!buffer) { perror("malloc"); close(fd); return 1; }
    unsigned long lines = 0; ssize_t n;
    while ((n = read(fd, buffer, size)) > 0)
        for (ssize_t i = 0; i < n; ++i) if (buffer[i] == '\n') ++lines;
    if (n < 0) { perror("read"); free(buffer); close(fd); return 1; }
    printf("lines=%lu\n", lines);
    free(buffer); close(fd); return 0;
}