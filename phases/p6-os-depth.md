# Phase 6: OS Depth (weeks 10-13)

**Goal:** the depth pass. Real kernel structures (task_struct, mm_struct, VMAs), scheduling internals, memory hierarchy made visible by measurement. Labs 1-4.

## Books

| Have? | Book | Use |
|---|---|---|
| yes | Love, LKD3 | primary kernel tour. Caveat: 2010/kernel 2.6.34. Concepts hold; CFS is now EEVDF (kernel 6.6+), verify specifics on lwn.net |
| have | OSTEP | re-read targeted chapters at depth, with homework sims this time |
| yes | Drepper, cpumemory.pdf | sec 3, 4, 6, 7 |
| GET | Kerrisk, TLPI | lab reference: fork/exec ch 24-28, signals ch 20-22, mmap ch 49, /proc ch 12 |
| optional | CS:APP ch 6, 9 | gentler cache/VM angle + malloc lab source |

## Reading x lab schedule

Week 10: processes + syscalls
- OSTEP 4-6 re-read + homework sims (github.com/remzi-arpacidusseau/ostep-homework)
- LKD3 ch 3 (task_struct, clone flags, COW), ch 5 (syscall path)
- Lab: `labs/os/lab1-shell`

Week 11: scheduling
- OSTEP 7-10 (incl. multiprocessor ch 10, new this pass)
- LKD3 ch 4 (CFS: vruntime, rbtree, nice weights), then lwn.net "EEVDF" article for current state
- Lab: `labs/os/lab2-scheduler`

Week 12: memory
- OSTEP 15-22 depth + sims (relocation.py, paging-multilevel-translate.py)
- LKD3 ch 12 (pages, zones, slab), ch 15 (mm_struct, VMAs)
- Drepper sec 4
- Lab: `labs/os/lab3-malloc` (big one, spills into week 13)

Week 13: memory measured
- Drepper sec 3, 6, 7
- Lab: `labs/os/lab4-vm`
- Gregg ch 7 sections as needed when numbers look weird

Optional video: CMU 15-213 cache + malloc + VM lectures (2015 playlist).

## Done when

- [ ] Labs 1-4 pass their done-when criteria
- [ ] Can explain fork COW at page-table level (PTE write-protect, fault, copy)
- [ ] Can explain vruntime math and what EEVDF changed
- [ ] Can point at own stride-benchmark plot and name every latency cliff
- [ ] LD_PRELOADed own malloc under real binaries without crash
