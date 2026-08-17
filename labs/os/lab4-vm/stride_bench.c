/* Lab 4 Part D: stride benchmark (skeleton).
 *
 * Walk a 256 MiB array at increasing strides and print CSV
 * "stride,ns_per_access". Plot it and find the cliffs: cache line size,
 * L1/L2/L3 capacity effects, page size, TLB reach.
 *
 * Run pinned: taskset -c 0 ./stride_bench > stride.csv
 */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_BYTES (256UL << 20)
#define TOUCHES     (1UL << 26)   /* accesses per stride, tune if slow */

static double now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1e9 + ts.tv_nsec;
}

int main(void) {
    unsigned char *a = malloc(ARRAY_BYTES);
    if (!a) { perror("malloc"); return 1; }
    memset(a, 1, ARRAY_BYTES);   /* pre-fault everything so paging is not measured */

    size_t strides[] = {8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192};
    size_t n = sizeof(strides) / sizeof(strides[0]);

    printf("stride,ns_per_access\n");
    for (size_t s = 0; s < n; s++) {
        size_t stride = strides[s];
        volatile uint64_t sink = 0;
        (void)sink;

        double t0 = now_ns();
        /* TODO: perform TOUCHES accesses at this stride, wrapping with
         * index &= (ARRAY_BYTES - 1) or a modulo. Accumulate loaded bytes
         * into sink so the loop is not optimized away. */
        double t1 = now_ns();

        printf("%zu,%.3f\n", stride, (t1 - t0) / (double)TOUCHES);
    }
    free(a);
    return 0;
}
