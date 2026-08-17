/* Lab 5: false sharing demo. COMPLETE, runs out of the box.
 *
 * Four threads, each incrementing its OWN counter (no sharing, no locks).
 * Version A packs the counters into one cache line; version B pads each to
 * its own line. Same instruction count, wildly different speed.
 *
 * Usage: ./fs_demo [threads] [iters]      (defaults: 4, 100000000)
 * Explain the gap with Drepper cpumemory.pdf sec 3 (MESI: every write
 * invalidates the line in every other core's cache).
 */
#define _GNU_SOURCE
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THREADS 64
#define CACHELINE   64

static long packed[MAX_THREADS];                       /* all in ~1 line */

typedef struct { long v; char pad[CACHELINE - sizeof(long)]; } padded_t;
static padded_t padded[MAX_THREADS] __attribute__((aligned(CACHELINE)));

static long g_iters;

static void *run_packed(void *arg) {
    long idx = (long)arg;
    for (long i = 0; i < g_iters; i++)
        __atomic_fetch_add(&packed[idx], 1, __ATOMIC_RELAXED);
    return NULL;
}

static void *run_padded(void *arg) {
    long idx = (long)arg;
    for (long i = 0; i < g_iters; i++)
        __atomic_fetch_add(&padded[idx].v, 1, __ATOMIC_RELAXED);
    return NULL;
}

static double now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1e9 + ts.tv_nsec;
}

static double run(void *(*fn)(void *), int nthreads) {
    pthread_t tids[MAX_THREADS];
    double t0 = now_ns();
    for (long i = 0; i < nthreads; i++)
        pthread_create(&tids[i], NULL, fn, (void *)i);
    for (int i = 0; i < nthreads; i++)
        pthread_join(tids[i], NULL);
    return (now_ns() - t0) / 1e6;
}

int main(int argc, char **argv) {
    int nthreads = argc > 1 ? atoi(argv[1]) : 4;
    g_iters = argc > 2 ? atol(argv[2]) : 100000000L;
    if (nthreads < 1 || nthreads > MAX_THREADS) return 2;

    double ms_packed = run(run_packed, nthreads);
    double ms_padded = run(run_padded, nthreads);

    printf("threads=%d iters=%ld\n", nthreads, g_iters);
    printf("packed (false sharing): %8.1f ms\n", ms_packed);
    printf("padded (own lines):     %8.1f ms\n", ms_padded);
    printf("speedup from padding:   %.1fx\n", ms_packed / ms_padded);
    return 0;
}
