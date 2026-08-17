# Lab 3: Mini Message Queue (optional, Phase 10 week 28)

## Goal

Build a single-node message queue on the ideas from lab2-kv-wal: the queue IS an append-only log. After this you know why Kafka is "just a log with offsets" and where exactly-once delivery stops being real.

Prerequisite: lab2-kv-wal done (WAL append, fsync, crash recovery).

## Background reading

- DDIA ch 11 (logs, stream processing, delivery semantics)
- Kafka design doc: https://kafka.apache.org/documentation/#design (the "Design" section only)
- Own lab2 notes on fsync ordering

## Spec

Single process, text protocol on stdin (same style as lab2):

```
PUB <topic> <payload>          append message, reply OFFSET <n> after fsync
SUB <topic> <group>            register consumer group, reply OK
FETCH <topic> <group>          reply MSG <offset> <payload> (next unacked) or EMPTY
ACK <topic> <group> <offset>   advance committed offset, reply OK
STATS <topic>                  reply log size, per-group committed offsets
```

Storage:
- One append-only log file per topic, records length-prefixed + crc32 (reuse lab2 format)
- Offsets file per (topic, group): committed offset, updated on ACK
- Startup: scan logs, truncate torn tail (crc mismatch), load offsets

Semantics to implement AND document in NOTES.md:
- At-least-once: crash between FETCH and ACK redelivers. Demonstrate it.
- Explain in NOTES.md what it would take for exactly-once and why it needs consumer cooperation (idempotent handling or transactional offsets), not just server work.

## Milestones

1. PUB + FETCH single group, in-memory only
2. Log persistence + crash recovery of messages
3. Consumer groups + ACK + offset persistence
4. Torn-write handling (crc), redelivery demonstration
5. Stretch: log segments + retention (delete segments fully below all committed offsets)

## Done when

- [ ] tests/crash_redelivery.sh passes 10/10: random kill -9, restart, every published message either delivered+acked exactly once or redelivered, none lost
- [ ] Two groups consume same topic independently at different rates
- [ ] NOTES.md explains at-least-once vs exactly-once with evidence from own runs

## Hints

- Reuse lab2 crc32 and record format, do not reinvent
- fsync the log BEFORE replying OFFSET (that reply is the ack contract)
- Offsets file can be tiny: rewrite whole file + rename() for atomicity (classic trick, explain why rename is atomic in NOTES.md)
