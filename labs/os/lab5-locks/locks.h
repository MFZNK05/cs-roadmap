#ifndef LOCKS_H
#define LOCKS_H

#include <stdatomic.h>

/* ---- 1. test-and-set spinlock ---- */
typedef struct {
    atomic_int locked;          /* 0 = free, 1 = held */
} spinlock_t;

void spin_init(spinlock_t *l);
void spin_lock(spinlock_t *l);
void spin_unlock(spinlock_t *l);

/* ---- 2. ticket lock (FIFO fair) ---- */
typedef struct {
    atomic_uint next;           /* next ticket to hand out */
    atomic_uint serving;        /* ticket currently allowed in */
} ticketlock_t;

void ticket_init(ticketlock_t *l);
void ticket_lock(ticketlock_t *l);
void ticket_unlock(ticketlock_t *l);

/* ---- 3. futex-based blocking mutex ----
 * state: 0 = free, 1 = locked no waiters, 2 = locked with waiters */
typedef struct {
    atomic_int state;
} futexlock_t;

void futexlock_init(futexlock_t *l);
void futexlock_lock(futexlock_t *l);
void futexlock_unlock(futexlock_t *l);

#endif /* LOCKS_H */
