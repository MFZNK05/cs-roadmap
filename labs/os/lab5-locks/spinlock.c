/* Lab 5: test-and-set spinlock (skeleton). */
#include "locks.h"

void spin_init(spinlock_t *l) {
    atomic_init(&l->locked, 0);
}

void spin_lock(spinlock_t *l) {
    (void)l;
    /* TODO: loop until you atomically flip locked from 0 to 1.
     *
     * int expected = 0;
     * while (!atomic_compare_exchange_weak(...)) { expected = 0; relax; }
     *
     * Add a relax hint inside the loop (see README: PAUSE instruction).
     * Bonus after it works: test-and-test-and-set (spin on a plain load,
     * only CAS when the lock looks free) and compare bench numbers.
     */
}

void spin_unlock(spinlock_t *l) {
    (void)l;
    /* TODO: release the lock. A plain atomic store with
     * memory_order_release is enough. */
}
