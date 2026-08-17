/* Lab 5 benchmark harness. COMPLETE, do not modify (except to explore).
 *
 * N threads increment one shared counter iters times each under the chosen
 * lock. Reports wall time, ns per operation, and counter correctness.
 *
 * Usage: ./bench <none|spin|ticket|futex|pthread> <threads> <iters_per_thread>
 */
#define _GNU_SOURCE
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "locks.h"

static spinlock_t   g_spin;
static ticketlock_t g_ticket;
static futexlock_t  g_futex;
static pthread_mutex_t g_pmutex = PTHREAD_MUTEX_INITIALIZER;

static void none_lock(void)    {}
static void none_unlock(void)  {}
static void spin_lock_v(void)      { spin_lock(&g_spin); }
static void spin_unlock_v(void)    { spin_unlock(&g_spin); }
static void ticket_lock_v(void)    { ticket_lock(&g_ticket); }
static void ticket_unlock_v(void)  { ticket_unlock(&g_ticket); }
static void futex_lock_v(void)     { futexlock_lock(&g_futex); }
static void futex_unlock_v(void)   { futexlock_unlock(&g_futex); }
static void pthread_lock_v(void)   { pthread_mutex_lock(&g_pmutex); }
static void pthread_unlock_v(void) { pthread_mutex_unlock(&g_pmutex); }

typedef void (*lockfn_t)(void);

static struct {
    const char *name;
    lockfn_t lock, unlock;
} kinds[] = {
    { "none",    none_lock,    none_unlock },
    { "spin",    spin_lock_v,    spin_unlock_v },
    { "ticket",  ticket_lock_v,  ticket_unlock_v },
    { "futex",   futex_lock_v,   futex_unlock_v },
    { "pthread", pthread_lock_v, pthread_unlock_v },
};

static long counter;            /* deliberately NOT atomic: the lock's job */
static lockfn_t do_lock, do_unlock;
static long g_iters;
static pthread_barrier_t barrier;

static void *worker(void *arg) {
    (void)arg;
    pthread_barrier_wait(&barrier);
    for (long i = 0; i < g_iters; i++) {
        do_lock();
        counter++;
        do_unlock();
    }
    return NULL;
}

static double now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1e9 + ts.tv_nsec;
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "usage: %s <none|spin|ticket|futex|pthread> <threads> <iters_per_thread>\n",
                argv[0]);
        return 2;
    }
    size_t nkinds = sizeof(kinds) / sizeof(kinds[0]);
    size_t k;
    for (k = 0; k < nkinds; k++)
        if (!strcmp(argv[1], kinds[k].name)) break;
    if (k == nkinds) { fprintf(stderr, "unknown lock '%s'\n", argv[1]); return 2; }

    int nthreads = atoi(argv[2]);
    g_iters = atol(argv[3]);
    if (nthreads < 1 || g_iters < 1) { fprintf(stderr, "bad args\n"); return 2; }

    do_lock = kinds[k].lock;
    do_unlock = kinds[k].unlock;
    spin_init(&g_spin);
    ticket_init(&g_ticket);
    futexlock_init(&g_futex);
    counter = 0;

    pthread_barrier_init(&barrier, NULL, (unsigned)nthreads + 1);
    pthread_t *tids = malloc(sizeof(pthread_t) * (size_t)nthreads);
    for (int i = 0; i < nthreads; i++)
        pthread_create(&tids[i], NULL, worker, NULL);

    pthread_barrier_wait(&barrier);          /* release everyone at once */
    double t0 = now_ns();
    for (int i = 0; i < nthreads; i++)
        pthread_join(tids[i], NULL);
    double t1 = now_ns();
    free(tids);

    long expected = (long)nthreads * g_iters;
    double total_ops = (double)expected;
    printf("lock=%-8s threads=%-3d iters=%ld  elapsed=%.1f ms  ns/op=%.1f\n",
           kinds[k].name, nthreads, g_iters, (t1 - t0) / 1e6,
           (t1 - t0) / total_ops);
    printf("counter=%ld expected=%ld  RESULT: %s\n",
           counter, expected, counter == expected ? "OK" : "WRONG");
    return counter == expected ? 0 : 1;
}
