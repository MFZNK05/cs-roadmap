# Lab 4: Virtual Memory

## Goal

Make paging real. You will (1) implement a multi-level page table walk by hand, (2) implement the classic page replacement algorithms and reproduce Belady's anomaly, (3) measure demand paging on your actual machine with `mmap` and `mincore`, and (4) find the cache line, page, and TLB cliffs of your own CPU with a stride benchmark.

## Background reading

- OSTEP ch 18 (paging intro), 19 (TLB), 20 (multi-level tables), 21 (swapping mechanisms), 22 (swapping policies)
- LKD3 ch 12 (memory management), ch 15 (process address space, VMAs)
- Drepper `cpumemory.pdf` sec 3 (CPU caches), sec 4 (virtual memory)
- man pages: `mmap(2)`, `mincore(2)`, `getrusage(2)`, `proc(5)` (look at `/proc/self/stat` fields `minflt`/`majflt`)

## Spec

### Part A: page table walk simulator (`pagetable_sim.py`)

Toy MMU with 16-bit virtual addresses and a 2-level page table:

```
VA[15:12] = page directory index (4 bits)
VA[11:8]  = page table index    (4 bits)
VA[7:0]   = offset              (8 bits)
```

Physical memory is an array of 256-byte pages. Each PDE/PTE is one byte:
bit 7 = valid, bits 6:0 = physical page number.

Walk: `pde = mem[PDBR][pd_index]`. If invalid, fault. Else
`pte = mem[pde & 0x7f][pt_index]`. If invalid, fault. Else
`PA = ((pte & 0x7f) << 8) | offset`.

Input file (see `tests/pt_memdump.txt`): first line `PDBR <page>`, then
sparse entries `page:index=value` (all other bytes are 0x00, i.e. invalid).

Usage and EXACT output format (one line per address, lowercase hex, 4 digits):

```
python3 pagetable_sim.py tests/pt_memdump.txt 0x0011 0x0123 0xf000
0x0011 -> 0x6011
0x0123 -> fault(pte)
0xf000 -> fault(pde)
```

### Part B: replacement simulator (`replace_sim.py`)

Implement FIFO, LRU, Clock (second chance), and Optimal. CLI:

```
python3 replace_sim.py --algo fifo --frames 3 --refs "7 0 1 2 0 3 0 4 2 3 0 3 2 1 2 0 1 7 0 1"
faults=15
```

Last line of output must be exactly `faults=N`. You may print a per-step
trace above it.

Clock variant (follow exactly or the tests will disagree with you):
- Each frame has a reference bit. On a hit: set ref = 1, hand does not move.
- On a fault: scan from the hand; ref == 1 means clear it and advance;
  ref == 0 (or empty slot) means evict, insert the new page with ref = 1,
  then advance the hand one past the inserted frame.

### Part C: demand paging measurement (`mmap_measure.c`)

- Create (or reuse) a file of SIZE bytes (default 1 GiB, `--size` to override).
- `mmap` it, read one byte per page, time the pass (first touch: major faults).
- `munmap`, `mmap` again, repeat the pass (second touch: page cache hits).
- Report both times plus `minflt`/`majflt` deltas from `getrusage`.
- Use `mincore()` to print what fraction of the mapping is resident before
  and after each pass.

Expected result: second pass is orders of magnitude faster. Drop caches
(`echo 3 | sudo tee /proc/sys/vm/drop_caches`) between runs to get cold
numbers again.

### Part D: stride benchmark (`stride_bench.c`)

- Allocate a large array (256 MiB).
- For stride in {8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192} bytes:
  touch the array at that stride, many iterations, report ns per access.
- Output CSV `stride,ns_per_access` so you can plot it.

## Milestones

1. Part A passes the known-answer test.
2. Part B: FIFO and LRU match canonical fault counts.
3. Part B: Clock and Optimal match; Belady case reproduces (FIFO faults go UP with more frames).
4. Part C runs and shows the cold/warm gap.
5. Part D plotted (gnuplot, python, anything). Annotate the cliffs.

## Done when

- `tests/run_tests.sh` passes (parts A and B, known answers).
- You can point at each cliff in your Part D plot and name its cause
  (cache line size, L1/L2/L3 capacity, page size, TLB reach).
- You can explain why the Belady string misbehaves under FIFO but LRU is
  immune (hint: stack property).

## Hints

- Part A: parse `0x`-prefixed hex with `int(s, 16)` in Python.
- Part B Optimal: on a fault, evict the resident page whose next use is
  furthest in the future (never used again beats everything). Ties: evict
  the lowest-numbered page so output is deterministic.
- Part C: the read loop must actually use the byte you load, or the compiler
  deletes the loop. Accumulate into a `volatile` or returned checksum.
- Part C: `posix_fadvise(fd, 0, 0, POSIX_FADV_DONTNEED)` drops cache for one
  file without sudo (best effort).
- Part D: same dead-code warning. Also run with `taskset -c 0` to stop the
  scheduler from migrating you mid-measurement.
- Find your machine's real numbers first: `getconf LEVEL1_DCACHE_LINESIZE`,
  `lscpu | grep -i cache`, `getconf PAGESIZE`.
