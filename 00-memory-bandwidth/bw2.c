#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <pthread.h>

static double now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec * 1e-9;
}

typedef struct { uint64_t *p; size_t n; uint64_t sum; } job_t;

static void *work(void *arg) {
    job_t *j = arg;
    uint64_t s = 0;
    for (size_t i = 0; i < j->n; i++) s += j->p[i];
    j->sum = s;
    return NULL;
}

int main(int argc, char **argv) {
    int T = argc > 1 ? atoi(argv[1]) : 1;
    if (T < 1 || T > 16) T = 1;
    size_t bytes = 256u * 1024 * 1024;
    size_t n = bytes / sizeof(uint64_t);
    uint64_t *a = malloc(bytes);
    if (!a) { printf("bellek yok\n"); return 1; }
    for (size_t i = 0; i < n; i++) a[i] = i;

    pthread_t th[16];
    job_t jobs[16];
    size_t chunk = n / T;
    double best = 1e9;
    uint64_t total = 0;
    for (int r = 0; r < 10; r++) {
        double t0 = now();
        for (int k = 0; k < T; k++) {
            jobs[k].p = a + k * chunk;
            jobs[k].n = (k == T - 1) ? n - k * chunk : chunk;
            pthread_create(&th[k], NULL, work, &jobs[k]);
        }
        for (int k = 0; k < T; k++) {
            pthread_join(th[k], NULL);
            total += jobs[k].sum;
        }
        double t = now() - t0;
        if (t < best) best = t;
    }
    printf("%d thread: %.2f GB/s (toplam %llu)\n",
           T, bytes / best / 1e9, (unsigned long long)total);
    free(a);
    return 0;
}
