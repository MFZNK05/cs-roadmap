# Phase 7: DBMS Depth (weeks 14-16)

**Goal:** storage engine internals: how B+ trees, buffer pools, locking, MVCC and WAL actually work. Build two of them.

## Books / resources

| Have? | Resource | Use |
|---|---|---|
| free | CMU 15-445 lectures 9-20ish | primary: joins, query execution/optimization, 2PL, timestamp ordering, MVCC, logging + ARIES recovery, intro distributed DB |
| yes (doc) | `~/Documents/cs-fundamentals-roadmap.md` Part 2 | revision |
| optional buy | Petrov, Database Internals part 1 | if storage engines hook you |
| shelf | Gregg ch 9 (disks) | if fsync numbers surprise |

## Plan

Week 14: query execution + optimization lectures. Practice reading EXPLAIN ANALYZE on deliberately bad queries (drop an index, watch plan flip).
- Lab start: `labs/dbms/lab1-bptree`

Week 15: concurrency control lectures (2PL, deadlock detection, MVCC). Map to Postgres reality: SELECT ... FOR UPDATE, pg_locks, REPEATABLE READ vs SERIALIZABLE behavior, write a real write-skew reproduction in two psql sessions.
- Finish bptree lab

Week 16: logging + recovery (WAL, ARIES: redo/undo, checkpoints).
- Lab: `labs/dbms/lab2-kv-wal` (fsync + crash recovery, the point of the week)

## Done when

- [ ] B+ tree lab passes 100k-insert harness
- [ ] KV store survives 10/10 kill -9 crash tests
- [ ] Can reproduce write skew in two psql sessions and explain which isolation level stops it
- [ ] Can explain ARIES in 5 sentences (WAL rule, redo all, undo losers, checkpoints)
- [ ] Can explain why WAL is sequential-write fast vs in-place updates
