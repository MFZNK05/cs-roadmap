#ifndef THREADPOOL_H
#define THREADPOOL_H

typedef struct threadpool tp_t;

/* Create a pool with nthreads workers and a task queue of queue_cap slots.
 * Returns NULL on failure (or while unimplemented). */
tp_t *tp_create(int nthreads, int queue_cap);

/* Enqueue fn(arg). Blocks while the queue is full.
 * Returns 0 on success, -1 if the pool is shutting down. */
int tp_submit(tp_t *tp, void (*fn)(void *), void *arg);

/* Graceful shutdown: refuse new submits, run every already-queued task,
 * join all workers, free the pool. Returns 0 on success. */
int tp_shutdown(tp_t *tp);

#endif /* THREADPOOL_H */
