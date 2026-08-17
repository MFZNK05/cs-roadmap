# CS Core Roadmap: Breadth First, Then Depth

**Owner:** Faizan
**Started:** 2026-08-17
**Shape:** Two passes. Pass 1 = breadth sweep of everything (9 weeks). Pass 2 = depth rotations with labs (21 weeks). Parallel LLD track throughout.
**Budget:** ~10-12 hr/week alongside full-time work. 30 weeks nominal, expect ~34 with slack.

## Why this shape

- Breadth first: interview-ready vocabulary across all six areas early, cross-subject connections visible sooner, no single-topic burnout.
- Depth second: labs and hard reading land on already-mapped territory, so they stick.
- Re-reading between passes is spaced repetition, not waste.

## Pass 1: Breadth sweep (weeks 1-9)

| Weeks | Phase | Doc | Mini artifact |
|---|---|---|---|
| 1-2 | OS survey | [phases/p1-os-breadth.md](phases/p1-os-breadth.md) | `labs/os/lab0-pinspect` |
| 3-4 | Networks survey | [phases/p2-networks-breadth.md](phases/p2-networks-breadth.md) | `labs/networks/lab1-tcp-chat` milestone 1 |
| 5-6 | DBMS survey | [phases/p3-dbms-breadth.md](phases/p3-dbms-breadth.md) | toy schema + 10 queries + EXPLAIN |
| 7 | Distributed survey | [phases/p4-distributed-breadth.md](phases/p4-distributed-breadth.md) | sharding one-pager |
| 8-9 | HLD survey | [phases/p5-hld-breadth.md](phases/p5-hld-breadth.md) | 2 design docs (`labs/hld/`) |

**Checkpoint after week 9:** run the self-test checklists in each phase doc. All green before Pass 2.

## Pass 2: Depth rotations (weeks 10-30)

| Weeks | Phase | Doc | Labs |
|---|---|---|---|
| 10-13 | OS depth | [phases/p6-os-depth.md](phases/p6-os-depth.md) | `labs/os/lab1` to `lab4` |
| 14-16 | DBMS depth | [phases/p7-dbms-depth.md](phases/p7-dbms-depth.md) | `labs/dbms/lab1-bptree`, `lab2-kv-wal` |
| 17-19 | Networks depth | [phases/p8-networks-depth.md](phases/p8-networks-depth.md) | `labs/networks/lab1` full, `lab2-http-server`, `lab3-ebpf-sniffer` |
| 20-22 | Concurrency depth | [phases/p9-concurrency-depth.md](phases/p9-concurrency-depth.md) | `labs/os/lab5` to `lab7` |
| 23-28 | Distributed depth | [phases/p10-distributed-depth.md](phases/p10-distributed-depth.md) | `labs/distributed/` (MIT 6.824) |
| 29-30 | HLD consolidation | [phases/p11-hld-consolidation.md](phases/p11-hld-consolidation.md) | `labs/hld/` design docs, `labs/os/lab8-container`, k8s deploys |

## Parallel LLD track (whole run)

[phases/p12-lld-track.md](phases/p12-lld-track.md). 30-45 min/day. Philosophy of Software Design first, patterns via refactoring.guru, machine-coding rep every 2 weeks from week 10. Schedule in `labs/lld/README.md`.

## Bookshelf

Already own (in `~/Documents/`):

| Book | Used in |
|---|---|
| Stevens, TCP/IP Illustrated Vol 1 | P8 networks depth |
| Love, Linux Kernel Development 3e | P6 OS depth |
| Downey, Little Book of Semaphores | P9 concurrency |
| Herlihy & Shavit, Art of Multiprocessor Programming | P9 concurrency |
| Drepper, What Every Programmer Should Know About Memory (cpumemory.pdf) | P6 OS depth |
| Gregg, Systems Performance 2e | reference, pull chapters when measurements confuse |
| Rice, Learning eBPF | P8 networks depth (job synergy) |
| Coulouris, Distributed Systems 5e | P10 reference |
| Luksa, Kubernetes in Action | P11 hands-on |

Missing, acquire:

| Book | Priority | Why |
|---|---|---|
| OSTEP (free: pages.cs.wisc.edu/~remzi/OSTEP) | now | main OS textbook, P1 + P6 |
| Kleppmann, DDIA | before week 7 | backbone of P4, P10, P11 |
| Xu, System Design Interview Vol 1 | before week 8 | P5 + P11 |
| Ousterhout, A Philosophy of Software Design | now | LLD track opener |
| Kerrisk, The Linux Programming Interface (TLPI) | before week 10 | syscall reference for all OS/networks labs |
| Beej's Guide to Network Programming (free: beej.us/guide/bgnet) | before week 3 | socket labs |

Optional later: Petrov Database Internals (after P7), Clean Code (skim ch 1-10 only), CS:APP ch 6/7/9 (P6 supplement).

## Lecture links (all free)

- Berkeley CS162 (OS): https://cs162.org + playlist https://www.youtube.com/playlist?list=PLF2K2xZjNEf97A_uBCwEl61sdxWVP7VWC
- CMU 15-213 (systems/malloc/caches): 2015 playlist https://www.youtube.com/playlist?list=PLMDSb3PWPnvhsmuSZ5R7c1JY2kaSdYYdh
- MIT 6.S081/6.1810 (xv6, stretch): https://pdos.csail.mit.edu/6.S081/2020/schedule.html + https://www.youtube.com/playlist?list=PLTsf9UeqkReZHXWY9yJvTwLJWYYPcKEqK
- Kurose (networks breadth): https://gaia.cs.umass.edu/kurose_ross/lectures.php
- Stanford CS144 (networks labs, stretch): https://cs144.github.io
- CMU 15-445 (DBMS): https://15445.courses.cs.cmu.edu + https://www.youtube.com/@CMUDatabaseGroup
- MIT 6.824 (distributed): https://pdos.csail.mit.edu/6.824/
- Meta-index: https://csdiy.wiki/en/

## Rules of engagement

1. Reading before its lab, always.
2. Survey mode guard: pass the phase doc's self-test before moving on. Skimming that produces no recall is a restart, not progress.
3. One lab at a time. Done-when criteria in each lab README are the definition of done.
4. Existing docs are revision layers, not primary reads: `~/Documents/cs-fundamentals-roadmap.md` (OS/DBMS/CN interview reference), `~/Documents/lld-prep-assessment.md` (LLD checklist).
5. Gregg and Coulouris are shelf references. Do not cover-to-cover them.
