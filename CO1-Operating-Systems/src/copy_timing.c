#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec / 1e9; }
static int copy_file(size_t b, long *rc, long *wc, double *elapsed) {
    int in = open("large.bin", O_RDONLY); if (in < 0) { perror("open input"); return 1; }
    char name[40]; snprintf(name, sizeof name, "large_copy_%zu.bin", b);
    int out = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0600); if (out < 0) { perror("open output"); close(in); return 1; }
    char *buf = malloc(b); if (!buf) return 1; *rc = 0; *wc = 0; double start = now();
    for (;;) { ssize_t n = read(in, buf, b); (*rc)++; if (n < 0) { if (errno == EINTR) continue; perror("read"); return 1; } if (!n) break;
        ssize_t off = 0; while (off < n) { ssize_t w = write(out, buf + off, (size_t)(n - off)); if (w < 0) { if (errno == EINTR) continue; perror("write"); return 1; } off += w; (*wc)++; }
    }
    *elapsed = now() - start; free(buf); close(in); close(out); return 0;
}
int main(void) { size_t sizes[] = {4096, 65536, 1048576}; for (int i = 0; i < 3; i++) { long r, w; double sec; if (copy_file(sizes[i], &r, &w, &sec)) return 1; printf("buffer=%zu bytes read_calls=%ld write_calls=%ld elapsed=%.6f s\\n", sizes[i], r, w, sec); } return 0; }
