/* Lab 6 Part B: thread pool (skeleton). */
#include "threadpool.h"

#include <pthread.h>
#include <stdlib.h>

typedef struct {
    void (*fn)(void *);
    void *arg;
} task_t;

struct threadpool {
    pthread_mutex_t mtx;
    pthread_cond_t  not_empty;   /* workers wait here */
    pthread_cond_t  not_full;    /* submitters wait here */

    task_t *queue;               /* ring buffer of queue_cap tasks */
    int cap, head, tail, count;

    pthread_t *workers;
    int nthreads;
    int shutting_down;
};

/* Worker loop. TODO:
 *   lock
 *   while (count == 0 && !shutting_down) wait(not_empty)
 *   if (count == 0 && shutting_down) -> unlock, exit thread
 *   dequeue task, signal not_full, unlock
 *   run task OUTSIDE the lock
 */
static void *worker(void *arg) {
    struct threadpool *tp = arg;
    (void)tp;
    /* TODO */
    return NULL;
}

tp_t *tp_create(int nthreads, int queue_cap) {
    (void)nthreads; (void)queue_cap; (void)worker;
    /* TODO: allocate the struct, init mutex/condvars/ring, spawn workers.
     * Remove the early return once implemented. */
    return NULL;
}

int tp_submit(tp_t *tp, void (*fn)(void *), void *arg) {
    (void)tp; (void)fn; (void)arg;
    /* TODO:
     *   lock
     *   while (count == cap && !shutting_down) wait(not_full)
     *   if (shutting_down) -> unlock, return -1
     *   enqueue, signal not_empty, unlock, return 0
     */
    return -1;
}

int tp_shutdown(tp_t *tp) {
    (void)tp;
    /* TODO:
     *   lock; shutting_down = 1;
     *   broadcast BOTH condvars (idle workers AND blocked submitters);
     *   unlock; join every worker; destroy primitives; free everything.
     * Workers must drain the queue before exiting.
     */
    return -1;
}
