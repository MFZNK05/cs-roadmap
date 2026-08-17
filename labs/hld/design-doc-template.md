# Design Doc: <SYSTEM NAME>

Date:
Time-boxed: 90 min design + 30 min self-review
Status: draft / reviewed

## 1. Problem + requirements (10 min)

Functional (what it must do, 3-6 bullets):
-

Non-functional (pick the ones that matter, put numbers):
- Scale: DAU, rps read, rps write, read:write ratio
- Latency target: p50 / p99
- Availability target:
- Consistency needs (where is stale OK, where never):
- Durability:

Out of scope (say it explicitly):
-

## 2. Back-of-envelope (5 min)

- QPS (avg and peak):
- Storage per year:
- Bandwidth:
- Cache size for hot set:

## 3. API (5 min)

Core endpoints/RPCs, request/response shapes, idempotency notes.

## 4. Data model (10 min)

Tables/collections, keys, indexes. Partition key choice + why. What is denormalized + why.

## 5. High-level design (20 min)

Diagram (ASCII fine). Every arrow labeled with protocol + sync/async. Walk the main read path and main write path step by step.

## 6. Deep dives (25 min, pick 2-3)

The interesting hard parts, e.g.: hot partition handling, cache invalidation strategy, exactly-what-happens-on-failure of component X, delivery semantics + retries + idempotency, fanout on write vs read.

## 7. Tradeoffs + alternatives (10 min)

- Chose X over Y because:
- What breaks first at 10x load:
- Single points of failure + mitigation:

## 8. Self-review (30 min, after)

- Diff against reference solution (Xu / DDIA index):
- Missed:
- Overbuilt:
- Add to mistakes.md:
