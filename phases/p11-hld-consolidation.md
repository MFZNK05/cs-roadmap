# Phase 11: HLD Consolidation (weeks 29-30)

**Goal:** convert Phase 10 depth into derived (not memorized) system design answers. Deploy own projects on k8s to close theory-practice gap.

## Books

| Have? | Book | Use |
|---|---|---|
| have | Xu Vol 1 | redo the hard designs COLD (no reread first): KV store, news feed, chat, notification. Compare against week 8-9 attempts, diff should be dramatic |
| yes | Luksa, Kubernetes in Action | ch 1-11 (pods, deployments, services, volumes, config). Skim what Neverinstall work already taught |
| have | DDIA | index reference during design docs |
| optional | Xu Vol 2 | proximity service, distributed message queue chapters if hungry |

## Plan

Week 29: design docs
- 3 full docs using `labs/hld/design-doc-template.md`: (1) URL shortener with real estimates, (2) notification system, (3) design nisb-inspect-like observability pipeline (agents, ingestion, storage, query), the work-relevant one
- Each doc: 90 min timed, then 30 min self-review against DDIA index

Week 30: deploy
- Container internals first: `labs/os/lab8-container` (tinyctr: namespaces, rootfs, cgroups v2 in Go). One weekend. Do it BEFORE the k8s work below so pods are not magic. Also fine to pull earlier as Go warmup before Phase 10's 6.824 labs
- kind or minikube local cluster
- Deploy own artifacts: HTTP server (Phase 8) + KV store (Phase 7) behind a Service, 3 replicas, liveness/readiness probes, resource limits
- Kill pods mid-request, watch behavior, one-page writeup: what k8s gave for free vs what the app had to handle (idempotency, retries, connection draining)

## Done when

- [ ] 3 design docs done, self-reviewed
- [ ] Cold Xu redos measurably better than week 8-9 attempts (check mistakes.md)
- [ ] Own services running on local k8s with probes + limits
- [ ] Pod-kill writeup done
- [ ] Can answer "how would you scale X" by deriving from replication/partitioning/consistency first principles, not memorized boxes
