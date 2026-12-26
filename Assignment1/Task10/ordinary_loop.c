#include <stdio.h>
static volatile long sink;
static void ordinary_function(long x) { sink += x & 1L; }
int main(void)
{
    for (long i = 0; i < 1000000L; ++i) ordinary_function(i);
    printf("ordinary calls=1000000 checksum=%ld\n", sink);
    return 0;
}