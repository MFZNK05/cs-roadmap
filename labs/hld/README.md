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
