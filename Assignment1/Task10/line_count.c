#include <stdio.h>
#include <stdlib.h>
int main(int argc, char **argv)
{
    if (argc != 3) { fprintf(stderr, "Usage: %s FILE BUFFER_SIZE\n", argv[0]); return 2; }
    char *end = NULL;
    unsigned long size = strtoul(argv[2], &end, 10);
    if (*argv[2] == '\0' || *end != '\0' || size == 0) {
        fprintf(stderr, "Buffer size must be a positive integer.\n"); return 2;
    }
    FILE *fp = fopen(argv[1], "rb");
    if (!fp) { perror("fopen"); return 1; }
    char *buffer = malloc(size);
    if (!buffer) { perror("malloc"); fclose(fp); return 1; }
    size_t n; unsigned long lines = 0;
    while ((n = fread(buffer, 1, size, fp)) > 0)
        for (size_t i = 0; i < n; i++) if (buffer[i] == '\n') lines++;
    if (ferror(fp)) { perror("fread"); free(buffer); fclose(fp); return 1; }
    printf("lines=%lu\n", lines);
    free(buffer); fclose(fp); return 0;
}