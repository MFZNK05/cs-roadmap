# HLD Lab: Design Docs

Not a coding lab. Deliverable = written design docs, timed, self-reviewed. Template: `design-doc-template.md`. Docs go in `designs/`, mistakes log in `mistakes.md`.

## Assignments

Pass 1 (Phase 5, weeks 8-9):
1. Rate limiter
2. Chat system

Pass 2 (Phase 11, weeks 29-30):
3. URL shortener (with real estimates, boring on purpose, precision is the point)
4. Notification system
5. Observability pipeline (nisb-inspect-shaped: agents, ingestion, storage, query). Work-relevant, no reference solution exists, that is the point.

Plus cold redos of Xu chapters (KV store, news feed) compared against pass-1 attempts.

## Extended practice pool (AlgoMaster problem list, post-roadmap reps)

After week 30, one per week keeps the muscle. Ordered by value for entry-level SDE:

Easy: distributed cache, distributed KV store, authentication system, load balancer, CDN.
Medium: notification service, distributed job scheduler, Twitter, WhatsApp, rate limiter, distributed message queue (Kafka-shaped), analytics platform (metrics + logging, nisb-inspect adjacent), payment system.
Hard: web crawler at scale, Dropbox, S3-style cloud storage, distributed locking service, Uber, Google Docs (OT/CRDT rabbit hole, only if curious).

Same protocol: template, 90 min, self-review, mistakes.md entry.

## Rules

- Attempt BEFORE reading any reference solution. Always.
- 90 min hard stop for the doc, 30 min self-review after.
- Every doc ends with an entry in `mistakes.md`: what was missed, what was overbuilt.
- Numbers everywhere. "Lots of traffic" is banned; "1200 rps peak, 3:1 read:write" is the standard.

## mistakes.md format

```
## <date> <system>
Missed: ...
Overbuilt: ...
Pattern emerging: ...
```

The "pattern emerging" line is the compounding asset. Reread it before any interview.
