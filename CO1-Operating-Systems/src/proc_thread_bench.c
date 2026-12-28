#define _GNU_SOURCE
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#define N 1000
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec / 1e9; }
static void *thread_fn(void *p) { (void)p; return NULL; }
int main(void) {
    double start = now(); int made = 0;
    for (int i = 0; i < N; i++) { pid_t p = fork(); if (p < 0) { perror("fork"); break; } if (p == 0) _exit(0); made++; }
    for (int i = 0; i < made; i++) { int status; if (wait(&status) < 0) { perror("wait"); return 1; } }
    double proc = now() - start;
    start = now(); pthread_t *threads = calloc(N, sizeof *threads); if (!threads) return 1; int created = 0;
    for (int i = 0; i < N; i++) { int e = pthread_create(&threads[i], NULL, thread_fn, NULL); if (e) { fprintf(stderr, "pthread_create: %d\\n", e); break; } created++; }
    for (int i = 0; i < created; i++) pthread_join(threads[i], NULL);
    double thr = now() - start; free(threads);
    printf("processes: %d/%d completed in %.6f seconds\\n", made, N, proc);
    printf("threads:   %d/%d completed in %.6f seconds\\n", created, N, thr);
    return (made != N || created != N);
}
