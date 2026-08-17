/* Lab 5: ticket lock (skeleton). Deli counter: take a number, wait for it. */
#include "locks.h"

void ticket_init(ticketlock_t *l) {
    atomic_init(&l->next, 0);
    atomic_init(&l->serving, 0);
}

void ticket_lock(ticketlock_t *l) {
    (void)l;
    /* TODO:
     *   unsigned my = atomic_fetch_add(&l->next, 1);
     *   spin (with relax hint) until atomic_load(&l->serving) == my
     */
}

void ticket_unlock(ticketlock_t *l) {
    (void)l;
    /* TODO: advance serving by one. fetch_add is fine; only the holder
     * ever writes serving, so a load+store also works. */
}
