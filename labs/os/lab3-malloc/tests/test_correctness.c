/*
 * Correctness tests for mymalloc. Linked directly against mymalloc.c
 * (your malloc overrides libc's at link time), so mm_get_stats works.
 *
 * Passes only once the allocator is implemented; the skeleton fails
 * the first assert by design.
 */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "mymalloc.h"

static struct mm_stats snap(void)
{
    struct mm_stats s;
    mm_get_stats(&s);
    return s;
}

int main(void)
{
    /* 1. basic allocation is usable memory */
    char *p = malloc(100);
    assert(p != NULL);
    memset(p, 0xAB, 100);
    assert((unsigned char)p[0] == 0xAB && (unsigned char)p[99] == 0xAB);
    printf("PASS basic alloc\n");

    /* 2. 16-byte alignment for every size */
    for (size_t sz = 1; sz <= 64; sz++) {
        void *q = malloc(sz);
        assert(q != NULL);
        assert(((uintptr_t)q % 16) == 0);
        free(q);
    }
    printf("PASS alignment\n");

    /* 3. coalescing: freeing two adjacent blocks must merge them.
     * g stays allocated as a guard so the freed pair is not at the
     * top of the heap. */
    {
        char *sponge = malloc(64);       /* soak up leftover small hole */
        char *a = malloc(256);
        char *b = malloc(256);
        char *g = malloc(256);
        assert(sponge && a && b && g);
        struct mm_stats s0 = snap();
        free(a);
        free(b);
        struct mm_stats s2 = snap();
        /* merged: at most ONE new free block despite two frees */
        assert(s2.free_blocks <= s0.free_blocks + 1);
        assert(s2.free_bytes >= s0.free_bytes + 512);
        (void)sponge;
        (void)g;
    }
    printf("PASS coalescing\n");

    /* 4. calloc zeroes */
    {
        unsigned char *z = calloc(64, 4);
        assert(z != NULL);
        for (int i = 0; i < 256; i++)
            assert(z[i] == 0);
        printf("PASS calloc\n");
    }

    /* 5. realloc preserves contents across growth */
    {
        char *r = malloc(100);
        assert(r != NULL);
        for (int i = 0; i < 100; i++)
            r[i] = (char)(i ^ 0x5A);
        r = realloc(r, 5000);
        assert(r != NULL);
        for (int i = 0; i < 100; i++)
            assert(r[i] == (char)(i ^ 0x5A));
        printf("PASS realloc\n");
    }

    /* 6. deterministic stress: interleaved alloc/free, data integrity */
    {
        void *slot[64] = {0};
        size_t slot_sz[64] = {0};
        uint32_t seed = 12345;
        for (int i = 0; i < 5000; i++) {
            seed = seed * 1103515245u + 12345u;
            int k = (seed >> 16) % 64;
            if (slot[k]) {
                /* verify the fill pattern survived neighboring churn */
                unsigned char want = (unsigned char)(slot_sz[k] & 0xFF);
                unsigned char *m = slot[k];
                assert(m[0] == want && m[slot_sz[k] - 1] == want);
                free(slot[k]);
                slot[k] = NULL;
            } else {
                size_t sz = ((seed >> 8) % 2048) + 1;
                slot[k] = malloc(sz);
                assert(slot[k] != NULL);
                memset(slot[k], (int)(sz & 0xFF), sz);
                slot_sz[k] = sz;
            }
        }
        for (int k = 0; k < 64; k++)
            if (slot[k])
                free(slot[k]);
        printf("PASS stress\n");
    }

    struct mm_stats fin = snap();
    printf("final stats: heap=%zu alloc_blocks=%zu free_blocks=%zu free_bytes=%zu\n",
           fin.heap_bytes, fin.alloc_blocks, fin.free_blocks, fin.free_bytes);

    printf("ALL TESTS PASSED\n");
    return 0;
}
