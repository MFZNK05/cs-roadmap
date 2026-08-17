/* Lab 4 Part C: demand paging measurement (skeleton).
 *
 * Map a big file, touch every page twice, and watch the first pass pay
 * major faults while the second rides the page cache.
 *
 * Usage: ./mmap_measure [--size BYTES] [--file PATH]
 * Defaults: 1 GiB, ./mmap_testfile
 *
 * Expected output shape (numbers yours):
 *   resident before pass 1: 0.0%
 *   pass 1 (cold): 2417.3 ms   majflt +262144  minflt +...
 *   resident after pass 1: 100.0%
 *   pass 2 (warm): 41.2 ms     majflt +0       minflt +...
 */
#define _GNU_SOURCE
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

__attribute__((unused))         /* you will use this in your timing code */
static double now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6;
}

/* Return fraction [0.0, 1.0] of the mapping currently resident.
 * TODO: call mincore(addr, len, vec) with one unsigned char per page and
 * count entries with bit 0 set. */
__attribute__((unused))
static double resident_fraction(void *addr, size_t len, long pagesz) {
    (void)addr; (void)len; (void)pagesz;
    /* TODO */
    return -1.0;
}

/* Read one byte per page across the mapping; return a checksum so the
 * compiler cannot delete the loop. TODO: implement. */
__attribute__((unused))
static uint64_t touch_pass(volatile unsigned char *p, size_t len, long pagesz) {
    (void)p; (void)len; (void)pagesz;
    uint64_t sum = 0;
    /* TODO */
    return sum;
}

__attribute__((unused))
static void fault_counts(long *minflt, long *majflt) {
    struct rusage ru;
    getrusage(RUSAGE_SELF, &ru);
    *minflt = ru.ru_minflt;
    *majflt = ru.ru_majflt;
}

int main(int argc, char **argv) {
    size_t size = 1UL << 30;
    const char *path = "./mmap_testfile";
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--size") && i + 1 < argc) size = strtoull(argv[++i], NULL, 0);
        else if (!strcmp(argv[i], "--file") && i + 1 < argc) path = argv[++i];
    }
    long pagesz = sysconf(_SC_PAGESIZE);
    (void)pagesz;               /* used once you implement the passes */

    /* Create the backing file if needed (ftruncate makes a sparse file;
     * that is fine, sparse reads still fault). */
    int fd = open(path, O_RDWR | O_CREAT, 0644);
    if (fd < 0) { perror("open"); return 1; }
    struct stat st;
    fstat(fd, &st);
    if ((size_t)st.st_size < size && ftruncate(fd, (off_t)size) != 0) {
        perror("ftruncate"); return 1;
    }

    /* TODO:
     *   1. mmap the file PROT_READ, MAP_SHARED.
     *   2. print resident_fraction.
     *   3. fault_counts before, touch_pass, fault_counts after, print deltas + time.
     *   4. print resident_fraction again.
     *   5. munmap, mmap again, repeat the timed pass (warm).
     *   6. optional: posix_fadvise(fd, 0, 0, POSIX_FADV_DONTNEED) and do a
     *      third pass to see how much cache you got back.
     */
    fprintf(stderr, "TODO: implement (see README part C)\n");

    close(fd);
    return 0;
}
