#include <stdio.h>
#include <unistd.h>
int main(void)
{
    long sum = 0;
    for (long i = 0; i < 1000000L; ++i) sum += (long)getpid();
    printf("getpid calls=1000000 checksum=%ld\n", sum);
    return 0;
}