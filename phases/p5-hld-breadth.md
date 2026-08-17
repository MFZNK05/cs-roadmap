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

## Building-blocks checklist (complete, scraped from AlgoMaster)

Source: AlgoMaster system design roadmap (github.com/ashishps1/awesome-system-design-resources + blog.algomaster.io/p/30-system-design-concepts). Every topic below is on their list; mapping shows where THIS roadmap covers it. "Article" = one ~20 min read; blog.algomaster.io has a post per topic, Hello Interview equivalents work too. Tick only when you can explain it 2 minutes unprompted. Anything unticked after week 9 rolls into Phase 11.

Core concepts:
- [ ] Scalability, vertical vs horizontal (Xu ch 1)
- [ ] Availability + reliability + fault tolerance (DDIA ch 1, done Phase 4)
- [ ] SPOF + failover (article; also section 7 of every design doc)
- [ ] Latency vs throughput vs bandwidth (estimates cheat-sheet)
- [ ] Consistent hashing + virtual nodes (Xu ch 5)
- [ ] CAP theorem (Phase 4)

Networking:
- [ ] OSI, IP, DNS, HTTP/HTTPS, TCP vs UDP, checksums (Phase 2 done; revisit if shaky)
- [ ] Proxy vs reverse proxy (article)
- [ ] Load balancing: L4 vs L7, algorithms (round robin, least-conn, hash) (Xu ch 1 + article)

APIs:
- [ ] REST design + REST vs GraphQL vs RPC (article)
- [ ] API gateway: vs reverse proxy, what it adds (article)
- [ ] WebSockets + long polling vs SSE (Xu chat ch)
- [ ] Webhooks (article)
- [ ] Idempotency (article)
- [ ] Rate limiting: token bucket, sliding window (Xu ch 4)

Databases:
- [ ] ACID, indexes, denormalization (Phase 3 done)
- [ ] SQL vs NoSQL + database types (KV, doc, column, graph) (Xu KV ch + DDIA ch 2)
- [ ] Sharding + vertical partitioning, hot keys, resharding (Xu + DDIA ch 6)
- [ ] Replication: leader/follower, sync vs async (DDIA ch 5)
- [ ] Quorum W+R>N (Xu KV ch)
- [ ] Bloom filters (article; DDIA LSM section)
- [ ] Database scaling story: replicas, cache, shard, in that order (Xu ch 1)

Caching:
- [ ] Strategies: cache-aside, read-through, write-through, write-back (article)
- [ ] Eviction: LRU/LFU/TTL (LLD track LRU rep reinforces)
- [ ] Distributed caching: Redis patterns, stampede protection (article)
- [ ] CDN: push vs pull, invalidation (article + Xu YouTube ch)

Async communication:
- [ ] Message queues vs pub/sub, DLQ, delivery semantics (Xu notification ch + article)
- [ ] Change data capture (CDC) (article)
- [ ] Batch vs stream processing (DDIA ch 10-11, Phase 10)

Distributed systems + microservices:
- [ ] Heartbeats + failure detection (article)
- [ ] Service discovery (article)
- [ ] Consensus (Phase 4 Raft base, Phase 10 depth)
- [ ] Distributed locking + fencing tokens (Kleppmann "How to do distributed locking" post)
- [ ] Gossip protocol (article)
- [ ] Circuit breaker (article)
- [ ] Disaster recovery: RTO/RPO, backup vs replica (article)
- [ ] Distributed tracing (formalize job knowledge, 1 page)

Architectural patterns:
- [ ] Client-server, microservices vs monolith, serverless, event-driven, P2P (one article each, survey level)

Tradeoff pairs (AlgoMaster top-15 list, know cold):
- [ ] Strong vs eventual consistency (Phase 4)
- [ ] Stateful vs stateless design (Xu ch 1)
- [ ] Push vs pull architecture (news feed ch)
- [ ] Sync vs async communication (queues above)
- [ ] Concurrency vs parallelism (Phase 1 OS)

Specialized blocks (from 30-concepts list + problem set):
- [ ] Blob storage shape: metadata DB + chunk store, S3-style (article; Xu Drive ch adjacent)
- [ ] Search: inverted index basics (article; autocomplete ch adjacent)
- [ ] AuthN/AuthZ: OAuth2 flow, JWT vs session (article)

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
