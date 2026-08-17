/*
 * cowdemo: prove that fork() is copy-on-write.
 *
 * Metric: Private_Dirty from /proc/self/smaps_rollup.
 *   - right after fork, the child's arena pages are SHARED with the parent
 *     (both page tables point at the same physical frames, marked read-only)
 *   - the child's first write to each page triggers a page fault; the kernel
 *     copies the frame and the page becomes PRIVATE and DIRTY in the child
 *
 * Expected output shape (numbers vary):
 *   PARENT_PRIVATE_DIRTY_PRE_FORK 66000
 *   CHILD_PRIVATE_DIRTY_PRE_WRITE 300
 *   CHILD_PRIVATE_DIRTY_POST_WRITE 66200
 *   PARENT_PRIVATE_DIRTY_FINAL 66000
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define ARENA_BYTES (64UL * 1024 * 1024)
#define PAGE 4096UL

/*
 * Return the Private_Dirty value (in kB) of the calling process,
 * parsed from /proc/self/smaps_rollup. Return -1 on failure.
 */
static long read_private_dirty(void)
{
    /* TODO:
     *  1. fopen /proc/self/smaps_rollup
     *  2. fgets loop; find the line starting with "Private_Dirty:"
     *  3. parse the kB number (sscanf "%*s %ld")
     */
    return -1;
}

int main(void)
{
    char *arena = malloc(ARENA_BYTES);
    if (!arena) {
        perror("malloc");
        return 1;
    }

    /* Touch every page so the parent owns resident, dirty pages. */
    for (size_t i = 0; i < ARENA_BYTES; i += PAGE)
        arena[i] = 1;

    printf("PARENT_PRIVATE_DIRTY_PRE_FORK %ld\n", read_private_dirty());

    /* Buffered stdio + fork duplicates unflushed output. Flush first. */
    fflush(stdout);

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        /* child */
        printf("CHILD_PRIVATE_DIRTY_PRE_WRITE %ld\n", read_private_dirty());
        fflush(stdout);

        /* TODO: write one byte to every page of the arena
         * (same loop shape as the parent's touch loop).
         * Each write forces the kernel to copy that page: COW in action. */

        printf("CHILD_PRIVATE_DIRTY_POST_WRITE %ld\n", read_private_dirty());
        fflush(stdout);
        _exit(0);
    }

    /* parent */
    int status;
    waitpid(pid, &status, 0);
    printf("PARENT_PRIVATE_DIRTY_FINAL %ld\n", read_private_dirty());

    free(arena);
    return 0;
}
