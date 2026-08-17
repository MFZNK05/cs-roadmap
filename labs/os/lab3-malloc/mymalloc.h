#ifndef MYMALLOC_H
#define MYMALLOC_H

#include <stddef.h>

struct mm_stats {
    size_t heap_bytes;    /* total bytes obtained from the OS        */
    size_t alloc_blocks;  /* blocks currently allocated              */
    size_t free_blocks;   /* free blocks currently in the heap       */
    size_t free_bytes;    /* sum of free block payload sizes         */
};

void *malloc(size_t size);
void  free(void *ptr);
void *calloc(size_t nmemb, size_t size);
void *realloc(void *ptr, size_t size);

void mm_get_stats(struct mm_stats *out);

#endif
