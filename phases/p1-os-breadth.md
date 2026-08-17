# Phase 1: OS Survey (weeks 1-2, breadth)

**Goal:** full map of OS: processes, scheduling, memory, concurrency vocabulary. Interview-level answers, no deep labs yet.

## Books

| Have? | Book | Use |
|---|---|---|
| get (free) | OSTEP, pages.cs.wisc.edu/~remzi/OSTEP | primary, chapters below |
| yes | Love, LKD3 | NOT this phase, saved for Phase 6 |
| yes (doc) | `~/Documents/cs-fundamentals-roadmap.md` Part 1 | summary/revision layer after each OSTEP block |

## Reading (speed-run, ~15 pages per chapter)

Week 1:
- OSTEP ch 4, 5, 6: process abstraction, fork/exec/wait, limited direct execution
- OSTEP ch 7, 8: scheduling basics + MLFQ
- OSTEP ch 13: address spaces

Week 2:
- OSTEP ch 18, 19: paging, TLB
- OSTEP ch 21: swapping/replacement policies
- OSTEP ch 26, 28: threads, locks (survey level)
- OSTEP ch 30, 31: condvars, semaphores (survey level)

Optional video: Berkeley CS162 lectures 1-8 (https://www.youtube.com/playlist?list=PLF2K2xZjNEf97A_uBCwEl61sdxWVP7VWC) if a chapter does not click.

## Artifact

`labs/os/lab0-pinspect`: small C tool reading /proc, proves COW with numbers. ~3 hr. Spec in its README.

## Done when

- [ ] Can draw process memory layout and name every segment
- [ ] Can explain fork + COW, exec, wait/zombie in 2 minutes
- [ ] Can state MLFQ's 4 rules and why boost exists
- [ ] Can walk one virtual address through a multi-level page table on paper
- [ ] Can explain TLB hit vs miss cost and what flushes it
- [ ] Can say when mutex vs semaphore vs condvar, one sentence each
- [ ] lab0 pinspect done, COW numbers observed
