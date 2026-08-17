# Phase 3: DBMS Survey (weeks 5-6, breadth)

**Goal:** SQL fluency + storage/index/transaction vocabulary. Know what a database does under the hood at map level.

## Books / resources

| Have? | Resource | Use |
|---|---|---|
| free | CMU 15-445: https://15445.courses.cs.cmu.edu + https://www.youtube.com/@CMUDatabaseGroup | lectures 1-8 at 1.5x |
| yes (doc) | `~/Documents/cs-fundamentals-roadmap.md` Part 2 | revision layer, interview answers |
| no, optional later | Petrov, Database Internals | only after Phase 7 if hooked |

No DBMS book needed this phase. Lectures + doc + practice cover it.

## Plan

Week 5: 15-445 lectures 1-4 (relational model, storage, buffer pool) + SQL reps. Install Postgres locally. Practice: joins (all kinds), GROUP BY + HAVING, subqueries, window functions (ROW_NUMBER, RANK, LAG). Source: pgexercises.com or LeetCode DB set.

Week 6: 15-445 lectures 5-8 (hash tables, B+ trees, index concurrency skim, sorting). Survey level from roadmap doc: ACID, isolation levels + anomalies, normalization 1NF-BCNF, 2PL vs MVCC one-paragraph each, WAL idea.

## Artifact

Toy app schema (pick anything: expense tracker, library): 5+ tables, FKs, 10 queries increasing difficulty, run EXPLAIN ANALYZE on 3 of them, write one paragraph on what the planner chose and why. Keep in `labs/dbms/breadth-artifact/`.

## Done when

- [ ] Can write a window function query cold
- [ ] Can explain B+ tree lookup + split at whiteboard level
- [ ] Can name 4 isolation levels + the anomaly each allows
- [ ] Can explain clustered vs secondary index, and when an index hurts
- [ ] Can read an EXPLAIN plan: seq scan vs index scan vs hash join
- [ ] Artifact done
