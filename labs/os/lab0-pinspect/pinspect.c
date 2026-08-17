/*
 * pinspect: inspect a live process through /proc.
 *
 * Usage: ./pinspect <pid>
 *
 * You implement:
 *   print_status() - identity and memory numbers from /proc/<pid>/status
 *   print_maps()   - labeled virtual address space from /proc/<pid>/maps
 *
 * See README.md for the exact output format.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>

/*
 * Print the Name, State, VmSize and VmRSS lines of /proc/<pid>/status
 * exactly as they appear in the file.
 * Return 0 on success, -1 if the file cannot be opened.
 */
static int print_status(pid_t pid)
{
    /* TODO:
     *  1. snprintf the path "/proc/<pid>/status"
     *  2. fopen it, return -1 on failure (perror)
     *  3. fgets loop; print lines whose prefix is one of:
     *     "Name:", "State:", "VmSize:", "VmRSS:"
     *  4. fclose
     */
    (void)pid;
    fprintf(stderr, "print_status: TODO\n");
    return -1;
}

/*
 * Print one labeled line per mapping in /proc/<pid>/maps:
 *
 *   <start>-<end> <perms> <size_kb> kB  <label>
 *
 * Labels: [text] [data] [heap] [stack] [lib] [anon] [other]
 * (bracket names like [heap]/[stack]/[vdso] pass through from the file).
 * End with:  total mapped: <N> kB
 */
static int print_maps(pid_t pid)
{
    /* TODO:
     *  1. readlink /proc/<pid>/exe into a buffer (it is NOT NUL-terminated
     *     by readlink; terminate it yourself). This identifies [text]/[data].
     *  2. open /proc/<pid>/maps, getline() loop.
     *  3. per line: sscanf start, end, perms; locate the pathname column
     *     (may be empty).
     *  4. decide the label, print, accumulate (end - start) into a total.
     */
    (void)pid;
    fprintf(stderr, "print_maps: TODO\n");
    return -1;
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s <pid>\n", argv[0]);
        return 1;
    }
    pid_t pid = (pid_t)atoi(argv[1]);
    if (pid <= 0) {
        fprintf(stderr, "bad pid: %s\n", argv[1]);
        return 1;
    }

    int rc = 0;
    rc |= print_status(pid);
    printf("\n");
    rc |= print_maps(pid);
    return rc ? 1 : 0;
}
