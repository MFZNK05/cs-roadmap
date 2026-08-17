/*
 * lab1-bptree: public API.
 */

#ifndef BPTREE_H
#define BPTREE_H

#include <stdint.h>
#include <stddef.h>

typedef struct bptree bptree;

/* Callback for range scans. Return 0 to continue, nonzero to stop early. */
typedef int (*bpt_range_cb)(int64_t key, void *value, void *ctx);

/* Create an empty tree. order >= 3 (max children per internal node).
 * Returns NULL on bad order or allocation failure. */
bptree *bpt_new(int order);

/* Insert key -> value. Overwrites value if key exists.
 * Returns 0 on success, -1 on allocation failure. */
int bpt_insert(bptree *t, int64_t key, void *value);

/* Point lookup. Returns stored value or NULL if key absent.
 * (NULL values are therefore indistinguishable from absent; the test
 * harness never stores NULL.) */
void *bpt_get(const bptree *t, int64_t key);

/* Visit every (key, value) with lo <= key <= hi in ascending key order.
 * Must walk the leaf chain, not re-descend per key.
 * Returns number of entries visited. */
size_t bpt_range(const bptree *t, int64_t lo, int64_t hi,
                 bpt_range_cb cb, void *ctx);

/* Number of keys stored. */
size_t bpt_count(const bptree *t);

/* Tree height (1 = root is a leaf). */
int bpt_height(const bptree *t);

/* Free all nodes. Does not free stored values. */
void bpt_free(bptree *t);

#endif /* BPTREE_H */
