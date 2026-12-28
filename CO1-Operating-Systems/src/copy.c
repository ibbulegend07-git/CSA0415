#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int copy_count(const char *src, const char *dst,
                      size_t bufsize, long *reads) {
    int in = open(src, O_RDONLY);
    if (in < 0) { perror("open input"); return -1; }

    int out = open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out < 0) { perror("open output"); close(in); return -1; }

    char *buf = malloc(bufsize);
    if (!buf) { perror("malloc"); close(in); close(out); return -1; }

    *reads = 0;
    for (;;) {
        ssize_t n = read(in, buf, bufsize);
        (*reads)++; /* includes the final read() that returns EOF */
        if (n < 0) {
            if (errno == EINTR) continue;
            perror("read"); free(buf); close(in); close(out); return -1;
        }
        if (n == 0) break;

        ssize_t off = 0;
        while (off < n) {
            ssize_t w = write(out, buf + off, (size_t)(n - off));
            if (w < 0) {
                if (errno == EINTR) continue;
                perror("write"); free(buf); close(in); close(out); return -1;
            }
            off += w;
        }
    }

    free(buf);
    close(in);
    close(out);
    return 0;
}

int main(void) {
    const char *src = "input.bin";
    const size_t sizes[] = {1, 512, 4096};

    for (size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++) {
        char dst[64];
        long reads = 0;
        snprintf(dst, sizeof(dst), "copy_%zu.bin", sizes[i]);
        if (copy_count(src, dst, sizes[i], &reads) != 0) return 1;
        printf("buffer %5zu bytes: %5ld read() calls\n", sizes[i], reads);
    }
    return 0;
}
