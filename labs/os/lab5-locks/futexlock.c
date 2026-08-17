/* Lab 5: futex-based blocking mutex (skeleton).
 *
 * The design glibc uses (simplified): state 0/1/2.
 * Uncontended lock/unlock never enters the kernel.
 * See "Futexes Are Tricky" (Drepper) for why state 2 exists at all.
 */
#include "locks.h"

#include <linux/futex.h>
#include <sys/syscall.h>
#include <unistd.h>

/* No glibc wrapper exists for futex; raw syscall it. */
static long futex(atomic_int *uaddr, int op, int val) {
    return syscall(SYS_futex, uaddr, op, val, NULL, NULL, 0);
}

void futexlock_init(futexlock_t *l) {
    atomic_init(&l->state, 0);
}

void futexlock_lock(futexlock_t *l) {
    (void)l; (void)futex;
    /* TODO:
     * 1. Fast path: CAS state 0 -> 1. Success: return, no syscall.
     * 2. Slow path: loop {
     *        if exchange(state, 2) == 0  -> we own it, return
     *        futex(&l->state, FUTEX_WAIT_PRIVATE, 2);   // sleep while state==2
     *    }
     *    FUTEX_WAIT returning EAGAIN/EINTR is normal; just loop.
     */
}

void futexlock_unlock(futexlock_t *l) {
    (void)l;
    /* TODO:
     *   if (atomic_exchange(&l->state, 0) == 2)
     *       futex(&l->state, FUTEX_WAKE_PRIVATE, 1);
     * Old value 1 means nobody waits: skip the syscall entirely.
     */
}
