# Lab 1: B+ Tree

## Goal

Implement an in-memory B+ tree with configurable order: insert, point lookup, and range scan via linked leaves. This is the data structure under almost every relational index (Postgres, MySQL/InnoDB, SQLite). After building one, 15-445's index lectures stop being slideware.

## Background

- CMU 15-445 lectures on B+ trees (two lectures: structure, then design choices)
- Your `cs-fundamentals-roadmap.md` DBMS index section for the interview framing
- Optional: CLRS B-tree chapter (B+ differences: values only in leaves, leaves linked)

Key properties to keep in your head while coding:

- Internal nodes hold only keys and child pointers; leaves hold keys and values.
- All leaves sit at the same depth.
- Leaves are chained left to right: range scan = find start leaf, walk the chain.
- A node holds at most `ORDER - 1` keys; overflowing nodes split and push a separator key up.

## Spec

Implement the API in `bptree.h` inside `bptree.c`:

- `bpt_new(order)`: create empty tree; order >= 3
- `bpt_insert(t, key, value)`: insert or overwrite; keys are `int64_t`, values are `void *`
- `bpt_get(t, key)`: point lookup, NULL if absent
- `bpt_range(t, lo, hi, cb, ctx)`: call `cb(key, value, ctx)` for every key in `[lo, hi]`, ascending order, using the leaf chain (no re-descending per key)
- `bpt_free(t)`: release everything
- `bpt_height(t)`, `bpt_count(t)`: used by the harness for sanity checks

Milestones, in order:

1. Leaf-only tree (a single sorted array): insert without split, get. Passes the small tests.
2. Leaf split + parent creation: tree of height 2 works.
3. Internal node split, arbitrary height: 100k random inserts pass.
4. Range scan over the leaf chain.
5. Stretch: delete with borrow/merge. Real systems often cheat here (tombstones, rebuild); understand why before skipping.

## Done when

- [ ] `make test` passes all harness sections: sequential inserts, 100k random inserts with verification against a shadow model, overwrite semantics, range scan ordering and completeness, height sanity (height <= ~log_{order/2}(n) + 1)
- [ ] No leaks: `valgrind --leak-check=full ./test_bptree` clean
- [ ] You can explain: why B+ and not binary tree for databases (fanout vs disk pages), why leaves are linked, what fill factor means

## Hints

- One struct for both node kinds with an `is_leaf` flag is simplest. Leaves use `vals[]`, internals use `kids[]`.
- Insert recursively; let the child report "I split, here is the separator key and the new right sibling", and let the parent absorb it. When the root splits, make a new root: this is the ONLY way height grows, and it grows at the top, never the bottom.
- Splitting a leaf: right half moves to the new node, separator = first key of the right node (COPY it up). Splitting an internal: middle key MOVES up, it does not stay in either child. This asymmetry is the classic bug.
- Keep a `find_pos` helper (first index with `keys[i] >= key`); linear scan is fine, binary search is polish.
- Debug by printing the tree level by level after every insert on a tiny order (order=3 forces splits constantly, best bug repro).
- The harness compares against a shadow `qsort`-ed array; when it reports a mismatch, replay the same seed with a smaller N to shrink the failing case.
