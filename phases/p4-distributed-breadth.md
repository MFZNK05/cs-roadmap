# Phase 4: Distributed Survey (week 7, breadth)

**Goal:** vocabulary + intuitions: replication, partitioning, consistency, consensus. Enough to make HLD week meaningful and DDIA deep-read fast later.

## Books / resources

| Have? | Resource | Use |
|---|---|---|
| GET NOW | Kleppmann, DDIA | ch 1-2 this week; whole book in Phase 10 |
| yes | Coulouris, Distributed Systems 5e | shelf reference only, do not start it |
| free | Raft visualization: http://thesecretlivesofdata.com/raft/ | 20 min, do it |
| free | MapReduce paper (Google, 2004) | skim: model + fault handling sections |

## Plan (one week, survey only)

- DDIA ch 1 (reliability/scalability/maintainability), ch 2 (data models)
- Raft visualization + Raft one-page summary in own words (leader election + log replication, no proofs)
- MapReduce paper skim
- Concept sheet, one paragraph each: replication (leader/follower, sync vs async), partitioning (hash vs range), CAP (and why "pick 2" is sloppy), linearizability vs eventual consistency, 2PC vs consensus, idempotency + retries

## Artifact

One-pager: take the Phase 3 toy app, answer: how to shard it, how to replicate it, what breaks first at 100x load, where is the consistency boundary. No right answer required, reasoning required.

## Done when

- [ ] Can explain leader election + log replication in Raft without notes
- [ ] Can explain hash vs range partitioning tradeoffs (hot spots, range scans)
- [ ] Can state CAP correctly (partition tolerance is not optional)
- [ ] Can explain why exactly-once delivery is a lie and what idempotency buys
- [ ] One-pager written
