#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

static long count_file(const char *path, long *lines, long *bytes, size_t buffer_size)
{
    char buf[4096];
    if (buffer_size == 0 || buffer_size > sizeof buf) return -1;
    int fd = open(path, O_RDONLY);
    if (fd < 0) return -1;
    long calls = 0;
    *lines = 0;
    *bytes = 0;
    for (;;) {
        ssize_t n = read(fd, buf, buffer_size);
        calls++;
        if (n == 0) break;
        if (n < 0) {
            if (errno == EINTR) continue;
            close(fd);
            return -1;
        }
        *bytes += n;
        for (ssize_t i = 0; i < n; i++)
            if (buf[i] == '\n') (*lines)++;
    }
    if (close(fd) < 0) return -1;
    return calls;
}

int main(int argc, char **argv)
{
    size_t buffer_size = 64;
    if (argc == 2) {
        char *end = NULL;
        unsigned long parsed = strtoul(argv[1], &end, 10);
        if (!end || *end != '\0' || parsed == 0 || parsed > 4096) {
            fprintf(stderr, "Usage: %s [buffer_size: 1..4096]\n", argv[0]);
            return 2;
        }
        buffer_size = (size_t)parsed;
    } else if (argc > 2) {
        fprintf(stderr, "Usage: %s [buffer_size: 1..4096]\n", argv[0]);
        return 2;
    }
    const char *text = "train 12 arrived\nplatform 2 clear\ndoors closed\nsignal green\nno fault\n";
    int fd = open("events.log", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) { perror("open events.log"); return 1; }
    size_t length = strlen(text);
    ssize_t written = write(fd, text, length);
    if (written < 0 || (size_t)written != length) {
        perror("write events.log"); close(fd); unlink("events.log"); return 1;
    }
    if (close(fd) < 0) { perror("close events.log"); unlink("events.log"); return 1; }
    long lines, bytes;
    long calls = count_file("events.log", &lines, &bytes, buffer_size);
    if (calls < 0) { perror("count_file"); unlink("events.log"); return 1; }
    printf("lines %ld, bytes %ld, read() calls %ld (buffer %zu bytes)\n",
           lines, bytes, calls, buffer_size);
    unlink("events.log");
    return 0;
}