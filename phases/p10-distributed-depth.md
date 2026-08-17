# Phase 10: Distributed Depth (weeks 23-28)

**Goal:** deepest block of the roadmap. DDIA cover-to-cover + Raft implemented with own hands (MIT 6.824 labs).

## Books / resources

| Have? | Resource | Use |
|---|---|---|
| have by now | Kleppmann, DDIA | primary, full read |
| yes | Coulouris 5e | reference for theory DDIA compresses: ch 14 (time, logical clocks), ch 15 (coordination/consensus), ch 18 (replication) |
| free | MIT 6.824: https://pdos.csail.mit.edu/6.824/ | labs 1-3, in Go |
| free | Papers: MapReduce, GFS, Raft (raft.github.io, read FULLY), Dynamo, Kafka design doc | after matching DDIA chapter |
| free | Optional second round: Bigtable, Spanner, ZooKeeper, Chubby, LSM-tree | only if hungry after core 5 |

## Plan

Weeks 23-24: DDIA part 1 + 2 start
- ch 3 (storage engines: LSM vs B-tree, ties Phase 7), ch 4 (encoding), ch 5 (replication), ch 6 (partitioning)
- Papers: GFS after ch 3, Dynamo after ch 5
- Lab: 6.824 Lab 1 MapReduce (read paper first). Go setup per course page. See `labs/distributed/README.md`

Weeks 25-27: consensus core
- DDIA ch 7 (transactions), ch 8 (trouble: clocks, partial failure), ch 9 (consistency + consensus)
- Raft paper full read + Coulouris ch 14-15 where lost
- Lab: 6.824 Lab 2 Raft (leader election, log replication, persistence). THE lab of the whole roadmap, budget 3 weeks, expect pain, do not skip the tests-in-a-loop discipline (run each test 50x, they are flaky-failure-finding by design)

Week 28: apply
- DDIA ch 10-12 (batch, stream, future) faster read. Kafka design doc after ch 11
- Message queue hands-on (~3 hr): local Kafka or Redpanda via docker. Topic with 3 partitions, produce/consume, two consumer groups, kill a consumer mid-stream, watch rebalance and offset behavior. Map every observation back to DDIA ch 11 terms
- Lab: 6.824 Lab 3 KV service on Raft (if Raft took 3 full weeks, this becomes stretch)
- Optional weekend lab: `labs/dbms/lab3-minimq`, build a mini message queue on the kv-wal foundations (append-only log segments, consumer offsets, ack + redelivery)

## Done when

- [ ] Raft lab passes full test suite 50 consecutive runs
- [ ] Can explain LSM vs B-tree write/read/space amplification tradeoffs
- [ ] Can explain linearizability vs serializability vs strict serializability
- [ ] Can explain why wall clocks cannot order events + what Lamport/vector clocks fix
- [ ] Can whiteboard Raft leader election incl. split vote + term rules from memory
- [ ] Read 5 papers, one-paragraph summary each in notes
