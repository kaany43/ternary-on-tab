#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <pthread.h>

#define N (128 * 1024 / 8)
#define R 4000

static double now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec * 1e-9;
}

typedef struct { uint64_t sum; } job_t;

static void *work(void *arg) {
    job_t *j = arg;
    uint64_t *p = malloc(N * 8);
    for (size_t i = 0; i < N; i++) p[i] = i;
    uint64_t s = 0;
    for (int r = 0; r < R; r++)
        for (size_t i = 0; i < N; i++) s += p[i] ^ r;
    j->sum = s;
    free(p);
    return NULL;
}

int main(int argc, char **argv) {
    int T = argc > 1 ? atoi(argv[1]) : 1;
    if (T < 1 || T > 16) T = 1;
    pthread_t th[16];
    job_t jobs[16];
    double t0 = now();
    for (int k = 0; k < T; k++) pthread_create(&th[k], NULL, work, &jobs[k]);
    uint64_t total = 0;
    for (int k = 0; k < T; k++) { pthread_join(th[k], NULL); total += jobs[k].sum; }
    double t = now() - t0;
    double gb = (double)T * N * 8 * R / 1e9;
    printf("%d thread: %.2f GB/s (toplam %llu)\n", T, gb / t, (unsigned long long)total);
    return 0;
}
