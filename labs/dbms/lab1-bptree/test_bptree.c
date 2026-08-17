/*
 * lab1-bptree: test harness (COMPLETE, do not edit; edit bptree.c).
 *
 * Deterministic: fixed seed, reproducible failures.
 * Sections:
 *   1. tiny sequential inserts + gets
 *   2. overwrite semantics
 *   3. 100k random inserts, verified against a shadow model
 *   4. range scan: order, bounds, completeness
 *   5. height sanity
 *
 * Values stored are (void *)(uintptr_t)(key * 2 + 1), never NULL, so a
 * lookup can be verified without extra bookkeeping.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>

#include "bptree.h"

#define ORDER   16
#define N_BIG   100000
#define SEED    0xC0FFEE

static int passed, failed;

#define CHECK(cond, ...) do {                                   \
    if (cond) { passed++; }                                     \
    else {                                                      \
        failed++;                                               \
        printf("FAIL %s:%d: ", __FILE__, __LINE__);             \
        printf(__VA_ARGS__);                                    \
        printf("\n");                                           \
    }                                                           \
} while (0)

static void *val_for(int64_t key)
{
    return (void *)(uintptr_t)((uint64_t)key * 2 + 1);
}

/* xorshift64: deterministic RNG, no libc rand() differences */
static uint64_t rng_state;
static uint64_t rng_next(void)
{
    uint64_t x = rng_state;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    return rng_state = x;
}

static int cmp_i64(const void *a, const void *b)
{
    int64_t x = *(const int64_t *)a, y = *(const int64_t *)b;
    return (x > y) - (x < y);
}

/* range callback: record keys visited */
struct range_ctx {
    int64_t *keys;
    size_t   n, cap;
    int      out_of_order;
};

static int range_cb(int64_t key, void *value, void *ctx)
{
    struct range_ctx *rc = ctx;
    if (value != val_for(key))
        rc->out_of_order = 1;   /* wrong value counts as failure too */
    if (rc->n > 0 && rc->keys[rc->n - 1] >= key)
        rc->out_of_order = 1;
    if (rc->n < rc->cap)
        rc->keys[rc->n] = key;
    rc->n++;
    return 0;
}

int main(void)
{
    int64_t *shadow = NULL;
    size_t n_shadow = 0;

    printf("== section 1: tiny sequential\n");
    {
        bptree *t = bpt_new(4);   /* small order forces early splits */
        CHECK(t != NULL, "bpt_new(4) returned NULL");
        if (!t) goto summary;

        for (int64_t k = 1; k <= 50; k++)
            CHECK(bpt_insert(t, k, val_for(k)) == 0,
                  "insert %" PRId64 " failed", k);

        CHECK(bpt_count(t) == 50, "count: want 50, got %zu", bpt_count(t));

        for (int64_t k = 1; k <= 50; k++)
            CHECK(bpt_get(t, k) == val_for(k),
                  "get %" PRId64 ": wrong or missing value", k);

        CHECK(bpt_get(t, 0) == NULL, "get(0) should be NULL");
        CHECK(bpt_get(t, 51) == NULL, "get(51) should be NULL");
        bpt_free(t);
    }

    printf("== section 2: overwrite\n");
    {
        bptree *t = bpt_new(ORDER);
        bpt_insert(t, 42, (void *)(uintptr_t)111);
        bpt_insert(t, 42, (void *)(uintptr_t)222);
        CHECK(bpt_count(t) == 1, "overwrite must not grow count (got %zu)",
              bpt_count(t));
        CHECK(bpt_get(t, 42) == (void *)(uintptr_t)222,
              "overwrite: stale value returned");
        bpt_free(t);
    }

    printf("== section 3: %d random inserts vs shadow model\n", N_BIG);
    {
        rng_state = SEED;
        bptree *t = bpt_new(ORDER);
        shadow = malloc(N_BIG * sizeof(int64_t));
        if (!shadow) { printf("harness OOM\n"); return 2; }

        for (int i = 0; i < N_BIG; i++) {
            /* range wider than N so most keys unique, some duplicates */
            int64_t k = (int64_t)(rng_next() % (N_BIG * 4));
            if (bpt_get(t, k) == NULL)
                shadow[n_shadow++] = k;
            if (bpt_insert(t, k, val_for(k)) != 0) {
                CHECK(0, "insert %" PRId64 " failed at i=%d", k, i);
                break;
            }
        }

        CHECK(bpt_count(t) == n_shadow,
              "count: want %zu, got %zu", n_shadow, bpt_count(t));

        qsort(shadow, n_shadow, sizeof(int64_t), cmp_i64);

        /* verify every inserted key, plus some definite misses */
        int bad = 0;
        for (size_t i = 0; i < n_shadow; i++)
            if (bpt_get(t, shadow[i]) != val_for(shadow[i]))
                bad++;
        CHECK(bad == 0, "%d of %zu keys wrong/missing after random load",
              bad, n_shadow);

        int false_hits = 0;
        for (int i = 0; i < 1000; i++) {
            int64_t k = (int64_t)(N_BIG * 4) + 1 + i;  /* outside key range */
            if (bpt_get(t, k) != NULL)
                false_hits++;
        }
        CHECK(false_hits == 0, "%d lookups hit for absent keys", false_hits);

        printf("== section 4: range scan\n");
        {
            struct range_ctx rc = {0};
            rc.cap = n_shadow;
            rc.keys = malloc(rc.cap * sizeof(int64_t));
            if (!rc.keys) { printf("harness OOM\n"); return 2; }

            /* full-range scan must return every key in order */
            size_t got = bpt_range(t, INT64_MIN, INT64_MAX, range_cb, &rc);
            CHECK(got == n_shadow,
                  "full range: want %zu entries, got %zu", n_shadow, got);
            CHECK(!rc.out_of_order, "full range: keys out of order "
                  "or values wrong");
            if (got == n_shadow && !rc.out_of_order) {
                int mism = memcmp(rc.keys, shadow,
                                  n_shadow * sizeof(int64_t)) != 0;
                CHECK(!mism, "full range: key set differs from shadow");
            }

            /* sub-range: [shadow[q1], shadow[q3]] */
            size_t q1 = n_shadow / 4, q3 = 3 * n_shadow / 4;
            size_t expect = q3 - q1 + 1;
            rc.n = 0; rc.out_of_order = 0;
            got = bpt_range(t, shadow[q1], shadow[q3], range_cb, &rc);
            CHECK(got == expect,
                  "sub range: want %zu entries, got %zu", expect, got);
            CHECK(!rc.out_of_order, "sub range: out of order");

            /* empty range */
            rc.n = 0; rc.out_of_order = 0;
            got = bpt_range(t, INT64_MAX - 5, INT64_MAX, range_cb, &rc);
            CHECK(got == 0, "empty range: want 0 entries, got %zu", got);

            free(rc.keys);
        }

        printf("== section 5: height sanity\n");
        {
            /* height <= log_{ceil(order/2)}(n) + 2 is generous; a linked
             * list masquerading as a tree fails this immediately. */
            int h = bpt_height(t);
            double minfan = (double)((ORDER + 1) / 2);
            int bound = 2;
            double cap = minfan;
            while (cap < (double)n_shadow) { cap *= minfan; bound++; }
            CHECK(h >= 1 && h <= bound,
                  "height %d outside sane bounds [1, %d] for n=%zu",
                  h, bound, n_shadow);
        }

        bpt_free(t);
    }

summary:
    free(shadow);
    printf("\npassed %d, failed %d\n", passed, failed);
    return failed ? 1 : 0;
}
