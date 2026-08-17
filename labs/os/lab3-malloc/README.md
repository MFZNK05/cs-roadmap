# Lab 3: mymalloc, a heap allocator

## Goal

Implement `malloc`, `free`, `calloc`, `realloc` on top of `sbrk`, with block splitting, coalescing of adjacent free blocks, and switchable first-fit / best-fit placement. Then the acid test: preload it under real programs (`ls`, `cat`) with `LD_PRELOAD` and watch them run on YOUR allocator.

This is the lab where OSTEP's free-space-management chapter stops being theory. Estimated time: 10 hours, the big one.

## Background reading

- OSTEP ch 17 (Free-Space Management: the whole design space of this lab), ch 13-14 (address space, memory API)
- CS:APP section 9.9 (Dynamic Memory Allocation) if you have it, the best worked treatment
- TLPI ch 7 (Memory Allocation)
- `man 2 sbrk`, `man 3 malloc` (read the NOTES section), `man 8 ld.so` (LD_PRELOAD)

## Spec

### API (mymalloc.h)

Standard `malloc/free/calloc/realloc` semantics, plus a stats hook the tests use:

```c
struct mm_stats {
    size_t heap_bytes;    /* total bytes obtained from the OS        */
    size_t alloc_blocks;  /* blocks currently allocated              */
    size_t free_blocks;   /* free blocks currently in the heap       */
    size_t free_bytes;    /* sum of free block payload sizes         */
};
void mm_get_stats(struct mm_stats *out);
```

### Requirements

1. **Heap growth**: `sbrk()` in chunks (grow by at least 4 KiB at a time; do not call sbrk per allocation). All blocks live in one contiguous region, address order.
2. **Block layout**: each block has a header (size, free flag, links). Keep an address-ordered list of ALL blocks (simplest coalescing story). Payloads aligned to 16 bytes.
3. **Placement**: first fit by default; best fit when the environment variable `MYMALLOC_STRATEGY=best` is set (read it once, lazily).
4. **Split**: when a free block is comfortably larger than the request, split it and keep the remainder free.
5. **Coalesce**: on `free`, merge with adjacent free neighbors (both sides). The tests verify this through `mm_get_stats` deltas.
6. **calloc**: overflow-checked multiply, zeroed memory. **realloc**: naive version first (malloc, memcpy, free); in-place growth into a free right neighbor is a stretch goal.
7. **Edge cases**: `malloc(0)` may return NULL or a unique pointer (pick one, document it); `free(NULL)` is a no-op; `realloc(NULL, n)` behaves as malloc, `realloc(p, 0)` as free.

### Not required

Thread safety (a single global lock is a stretch goal), returning memory to the OS, mmap for large allocations (also stretch goals, in that order).

## Milestones

1. Bump allocator: malloc carves from an sbrk'd chunk, free is a no-op. `tests/test_correctness` passes "basic alloc" only. Everything after this is bookkeeping.
2. Headers + free list: free marks blocks, malloc reuses them (first fit). Alignment test passes.
3. Split + coalesce. Coalescing test passes.
4. calloc + realloc. Full `test_correctness` green, including the stress loop.
5. `tests/ld_preload_test.sh` passes: `ls -la /` runs on your allocator.
6. Compare strategies: run the stress test with `MYMALLOC_STRATEGY=first` vs `best`, compare `free_blocks`/`free_bytes` (fragmentation) in the final stats.

## Done when

- `make && tests/test_correctness` prints `ALL TESTS PASSED`
- `tests/ld_preload_test.sh` prints PASS for both programs
- You can explain: why must the header be a multiple of the alignment, what does coalescing cost on each free, and why does first fit fragment differently than best fit?

## Hints

- NEVER call `printf` (or anything that allocates) inside the allocator: printf itself calls malloc, hello infinite recursion. Debug with `write(2, msg, len)` or by running `tests/test_correctness` under gdb.
- `LD_PRELOAD` means EVERY allocation in the target process hits your code before your allocator is "ready". Lazy-init on first call, and make `calloc` work early: `ls` calls it during startup.
- Keep a tiny invariant checker (walk the block list, assert sizes chain correctly to the heap top) and call it at the start of malloc/free in debug builds. It catches corruption at the corruption site instead of ten calls later.
- Alignment: round requested sizes with `(n + 15) & ~15UL`, and make `sizeof(struct header)` itself a multiple of 16 so payloads stay aligned.
- gdb on a preloaded process: `LD_PRELOAD=$PWD/libmymalloc.so gdb ls` inherits the preload into the debuggee via `set environment`, or simpler: debug `test_correctness`, it links your allocator directly.
- Optional external benchmark once green: the CS:APP malloc lab traces + grader (search "csapp malloc lab handout"); your API is compatible with minor glue.
