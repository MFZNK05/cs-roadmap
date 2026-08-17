# Phase 5: HLD Survey (weeks 8-9, breadth)

**Goal:** system design interview format + the standard building blocks (LB, cache, queue, CDN, sharded DB) wired into a repeatable method.

## Books / resources

| Have? | Resource | Use |
|---|---|---|
| GET | Xu, System Design Interview Vol 1 | primary, full speed pass |
| have by now | DDIA ch 1-2 (from Phase 4) | vocabulary base |
| free | ByteByteGo newsletter archive / Hello Interview blog | supplements, optional |

## Method (every chapter, non-negotiable)

1. Read the problem title only.
2. 20 minutes on paper: requirements, back-of-envelope estimates, API, data model, diagram, bottlenecks.
3. Then read Xu's solution. Diff against yours. Note what you missed in a running `mistakes.md`.

Chapters: rate limiter, consistent hashing, KV store, unique ID generator, URL shortener, web crawler, notification system, news feed, chat, autocomplete, YouTube, Google Drive (order as book).

## Estimates cheat-sheet to memorize this phase

- ~1M requests/day = ~12 rps; 100M/day = ~1200 rps
- Latency: RAM ~100ns, SSD ~100us, disk seek ~10ms, same-DC RTT ~0.5ms, cross-region ~50-150ms
- One server ballpark: ~10k-50k simple rps; Postgres single node: thousands of writes/s
- Storage: 1M rows x 1KB = ~1GB

## Artifacts

2 full design docs using template in `labs/hld/design-doc-template.md`:
1. Rate limiter (after its chapter)
2. Chat system (after its chapter)

Store in `labs/hld/designs/`.

## Done when

- [ ] Can run the 5-step method (requirements, estimates, API, high-level design, deep-dive) from memory
- [ ] Estimates cheat-sheet memorized, can size a system in 3 minutes
- [ ] Can explain when to cache, where (client/CDN/app/DB), and eviction/invalidations tradeoffs
- [ ] Can explain message queue role: decoupling, buffering, retry + DLQ
- [ ] 2 design docs written
- [ ] `mistakes.md` has entries for every chapter attempted
