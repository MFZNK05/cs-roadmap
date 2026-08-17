/* Lab 6 Part A: bounded buffer, producer-consumer (skeleton).
 *
 * main() is provided: 4 producers push 1..N each, 4 consumers pop and sum.
 * Received sum must equal sent sum. Implement bb_put / bb_get.
 */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define CAPACITY   8
#define NPROD      4
#define NCONS      4
#define PER_PROD   100000
#define POISON     (-1)          /* sentinel telling a consumer to exit */

typedef struct {
    int buf[CAPACITY];
    int head, tail, count;
    pthread_mutex_t mtx;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;
} bb_t;

static void bb_init(bb_t *b) {
    b->head = b->tail = b->count = 0;
    pthread_mutex_init(&b->mtx, NULL);
    pthread_cond_init(&b->not_full, NULL);
    pthread_cond_init(&b->not_empty, NULL);
}

static void bb_put(bb_t *b, int v) {
    (void)b; (void)v;
    /* TODO: lock; while full wait(not_full); enqueue at tail;
     * signal not_empty; unlock. Remember: while, never if. */
    fprintf(stderr, "TODO: implement bb_put\n");
    exit(1);
}

static int bb_get(bb_t *b) {
    (void)b;
    /* TODO: lock; while empty wait(not_empty); dequeue from head;
     * signal not_full; unlock; return value. */
    fprintf(stderr, "TODO: implement bb_get\n");
    exit(1);
}

/* ------------- provided driver, no need to touch below ------------- */

static bb_t bb;
static long long consumed_sum;          /* guarded by sum_mtx */
static pthread_mutex_t sum_mtx = PTHREAD_MUTEX_INITIALIZER;

static void *producer(void *arg) {
    (void)arg;
    for (int i = 1; i <= PER_PROD; i++)
        bb_put(&bb, i);
    return NULL;
}

static void *consumer(void *arg) {
    (void)arg;
    long long local = 0;
    for (;;) {
        int v = bb_get(&bb);
        if (v == POISON) break;
        local += v;
    }
    pthread_mutex_lock(&sum_mtx);
    consumed_sum += local;
    pthread_mutex_unlock(&sum_mtx);
    return NULL;
}

int main(void) {
    bb_init(&bb);
    pthread_t p[NPROD], c[NCONS];
    for (int i = 0; i < NPROD; i++) pthread_create(&p[i], NULL, producer, NULL);
    for (int i = 0; i < NCONS; i++) pthread_create(&c[i], NULL, consumer, NULL);
    for (int i = 0; i < NPROD; i++) pthread_join(p[i], NULL);
    for (int i = 0; i < NCONS; i++) bb_put(&bb, POISON);   /* one poison pill each */
    for (int i = 0; i < NCONS; i++) pthread_join(c[i], NULL);

    long long expected = (long long)NPROD * PER_PROD * (PER_PROD + 1) / 2;
    printf("sum=%lld expected=%lld  RESULT: %s\n", consumed_sum, expected,
           consumed_sum == expected ? "OK" : "WRONG");
    return consumed_sum == expected ? 0 : 1;
}
