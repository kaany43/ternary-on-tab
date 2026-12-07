
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

static double now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec * 1e-9;
}

int main(void) {
    size_t bytes = 256u * 1024 * 1024;
    size_t n = bytes / sizeof(uint64_t);
    uint64_t *a = malloc(bytes);
    if (!a) { printf("bellek yok\n"); return 1; }
    for (size_t i = 0; i < n; i++) a[i] = i;

    double best = 1e9;
    uint64_t sum = 0;
    for (int r = 0; r < 10; r++) {
        double t0 = now();
        for (size_t i = 0; i < n; i++) sum += a[i];
        double t = now() - t0;
        if (t < best) best = t;
    }
    printf("en iyi sure: %.4f s\n", best);
    printf("bant genisligi: %.2f GB/s\n", bytes / best / 1e9);
    printf("toplam: %llu\n", (unsigned long long)sum);
    free(a);
    return 0;
}
