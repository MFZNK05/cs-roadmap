/*
 * lab1-bptree: implementation skeleton.
 *
 * Suggested node layout (one struct, two roles):
 *
 *   leaf:     keys[0..n-1], vals[0..n-1], next -> right sibling
 *   internal: keys[0..n-1], kids[0..n]   (n+1 children)
 *
 * Capacity: an internal node has at most `order` children, so at most
 * order-1 keys. Give the arrays one extra slot so you can insert first
 * and split after (simpler than pre-splitting).
 */

#include <stdlib.h>
#include <string.h>

#include "bptree.h"

struct node {
    int      is_leaf;
    int      nkeys;
    int64_t *keys;              /* capacity: order (order-1 used + 1 spare) */
    union {
        void        **vals;    /* leaf: capacity order */
        struct node **kids;    /* internal: capacity order + 1 */
    } p;
    struct node *next;          /* leaf chain */
};

struct bptree {
    struct node *root;
    int          order;
    size_t       count;
    int          height;
};

/* ---- helpers ------------------------------------------------------- */

/* TODO: allocate a node of the right shape. */
static struct node *node_new(int order, int is_leaf)
{
    (void)order; (void)is_leaf;
    /* TODO */
    return NULL;
}

/* TODO: first index i in node with keys[i] >= key (n if none). */
static int find_pos(const struct node *n, int64_t key)
{
    (void)n; (void)key;
    /* TODO */
    return 0;
}

/* ---- API ------------------------------------------------------------ */

bptree *bpt_new(int order)
{
    if (order < 3)
        return NULL;
    bptree *t = calloc(1, sizeof(*t));
    if (!t)
        return NULL;
    t->order = order;
    t->height = 1;
    t->root = node_new(order, 1);
    if (!t->root) {
        free(t);
        return NULL;
    }
    return t;
}

/*
 * TODO: recursive insert.
 *
 * Suggested shape: a helper
 *   static struct node *insert_rec(bptree *t, struct node *n,
 *                                  int64_t key, void *value,
 *                                  int64_t *sep_out);
 * returning NULL normally, or the new right sibling plus *sep_out when
 * n split. main bpt_insert handles the root-split case by creating a
 * new root with two children (this is where t->height++ happens).
 *
 * Leaf split:     right node takes the upper half; separator = right
 *                 node's first key (copied up). Fix the leaf chain.
 * Internal split: middle key MOVES up; it lands in the parent, not in
 *                 either half.
 */
int bpt_insert(bptree *t, int64_t key, void *value)
{
    (void)t; (void)key; (void)value;
    /* TODO */
    return -1;
}

/* TODO: descend internals with find_pos, then scan the leaf. */
void *bpt_get(const bptree *t, int64_t key)
{
    (void)t; (void)key;
    /* TODO */
    return NULL;
}

/* TODO: descend to the leaf that could contain lo, then walk keys and
 * the leaf chain until key > hi or cb returns nonzero. */
size_t bpt_range(const bptree *t, int64_t lo, int64_t hi,
                 bpt_range_cb cb, void *ctx)
{
    (void)t; (void)lo; (void)hi; (void)cb; (void)ctx;
    /* TODO */
    return 0;
}

size_t bpt_count(const bptree *t) { return t ? t->count : 0; }

int bpt_height(const bptree *t) { return t ? t->height : 0; }

/* TODO: post-order free of all nodes (not the stored values). */
void bpt_free(bptree *t)
{
    if (!t)
        return;
    /* TODO: free nodes */
    free(t);
}
