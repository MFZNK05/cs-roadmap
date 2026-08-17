/* Lab 6 stress test. COMPLETE, do not modify.
 *
 * Submits NTASKS tasks that each increment an atomic counter, shuts the
 * pool down gracefully, and verifies not a single task was lost.
 *
 * Usage: ./stress_test [ntasks]     (default 1000000; tsan run uses fewer)
 */
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>

#include "threadpool.h"

static atomic_long done_count;

static void task(void *arg) {
    (void)arg;
    atomic_fetch_add(&done_count, 1);
}

int main(int argc, char **argv) {
    long ntasks = argc > 1 ? atol(argv[1]) : 1000000L;

    tp_t *tp = tp_create(8, 256);
    if (!tp) {
        fprintf(stderr, "tp_create returned NULL: threadpool not implemented yet\n");
        return 1;
    }

    for (long i = 0; i < ntasks; i++) {
        if (tp_submit(tp, task, NULL) != 0) {
            fprintf(stderr, "tp_submit failed at task %ld\n", i);
            return 1;
        }
    }
    if (tp_shutdown(tp) != 0) {
        fprintf(stderr, "tp_shutdown failed\n");
        return 1;
    }

    long done = atomic_load(&done_count);
    printf("tasks=%ld done=%ld  RESULT: %s\n", ntasks, done,
           done == ntasks ? "OK" : "WRONG");
    /* Bonus check: submit after shutdown must fail cleanly. The pool is
     * freed by shutdown in this design, so we cannot call it here; instead
     * verify inside your implementation with an assertion or a unit test. */
    return done == ntasks ? 0 : 1;
}
