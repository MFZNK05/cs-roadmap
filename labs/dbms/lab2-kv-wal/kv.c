/*
 * lab2-kv-wal: skeleton.
 *
 * Command loop and parsing are COMPLETE. You implement:
 *   - the hashtable        (milestone 1)
 *   - wal_open/wal_append  (milestone 2)
 *   - wal_replay           (milestone 3)
 *
 * Build: make
 * Run:   ./kv            (reads commands on stdin; see README for protocol)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#include "wal.h"

/* ---- hashtable (milestone 1) ---------------------------------------- */

#define NBUCKETS 1024

struct entry {
    char *key;
    char *val;
    struct entry *next;
};

static struct entry *buckets[NBUCKETS];

static unsigned hash_str(const char *s)
{
    unsigned h = 5381;
    while (*s)
        h = h * 33 + (unsigned char)*s++;
    return h % NBUCKETS;
}

/* TODO: insert or overwrite. Returns 0 ok, -1 OOM. */
static int ht_set(const char *key, const char *val)
{
    (void)key; (void)val; (void)hash_str;
    /* TODO */
    return -1;
}

/* TODO: returns value or NULL. */
static const char *ht_get(const char *key)
{
    (void)key;
    /* TODO */
    return NULL;
}

/* TODO: returns 0 if deleted, -1 if key absent. */
static int ht_del(const char *key)
{
    (void)key;
    /* TODO */
    return -1;
}

/* ---- WAL (milestones 2-3) -------------------------------------------- */

static int wal_fd = -1;

/* TODO (milestone 2): open WAL_FILE with O_CREAT|O_RDWR|O_APPEND, 0644.
 * Store fd in wal_fd. Return 0/-1. */
static int wal_open(void)
{
    /* TODO */
    return 0;   /* keep returning 0 until implemented so milestone 1 runs */
}

/* TODO (milestone 2): append one record per wal.h format, then fsync.
 * op is WAL_OP_SET or WAL_OP_DEL; val may be NULL for DEL (vlen 0).
 * Build the record in a stack buffer, compute crc over op..value,
 * ONE write() call for the whole record, then fsync(wal_fd).
 * Return 0 ok, -1 error. */
static int wal_append(uint8_t op, const char *key, const char *val)
{
    (void)op; (void)key; (void)val;
    /* TODO */
    return 0;   /* keep returning 0 until implemented so milestone 1 runs */
}

/* TODO (milestone 3): replay the log into the hashtable.
 * Read records from offset 0. For each: header fits? lengths sane
 * (0 < klen <= KV_MAX, vlen <= KV_MAX)? payload fully present? crc ok?
 * Apply (ht_set / ht_del) and advance. First failed check: stop and
 * ftruncate(wal_fd, offset_of_last_good_end), then lseek to end.
 * Return number of records applied, or -1 on hard error. */
static long wal_replay(void)
{
    /* TODO */
    return 0;
}

/* ---- command loop (COMPLETE) ----------------------------------------- */

int main(void)
{
    setvbuf(stdout, NULL, _IOLBF, 0);   /* line-buffered replies */

    if (wal_open() != 0) {
        fprintf(stderr, "cannot open %s: %s\n", WAL_FILE, strerror(errno));
        return 1;
    }
    long replayed = wal_replay();
    if (replayed < 0) {
        fprintf(stderr, "replay failed\n");
        return 1;
    }
    fprintf(stderr, "replayed %ld records\n", replayed);

    char line[2 * KV_MAX + 32];
    while (fgets(line, sizeof(line), stdin)) {
        char cmd[8], key[KV_MAX + 1], val[KV_MAX + 1];
        int n = sscanf(line, "%7s %256s %256s", cmd, key, val);

        if (n >= 1 && strcmp(cmd, "QUIT") == 0) {
            break;
        } else if (n == 3 && strcmp(cmd, "SET") == 0) {
            if (strlen(key) > KV_MAX || strlen(val) > KV_MAX) {
                printf("ERR too_long\n");
                continue;
            }
            if (wal_append(WAL_OP_SET, key, val) != 0) {
                printf("ERR wal\n");
                continue;
            }
            if (ht_set(key, val) != 0) {
                printf("ERR oom\n");
                continue;
            }
            printf("OK\n");
        } else if (n == 2 && strcmp(cmd, "GET") == 0) {
            const char *v = ht_get(key);
            if (v)
                printf("VALUE %s\n", v);
            else
                printf("NOT_FOUND\n");
        } else if (n == 2 && strcmp(cmd, "DEL") == 0) {
            if (ht_get(key) == NULL) {
                printf("NOT_FOUND\n");
                continue;
            }
            if (wal_append(WAL_OP_DEL, key, NULL) != 0) {
                printf("ERR wal\n");
                continue;
            }
            ht_del(key);
            printf("OK\n");
        } else {
            printf("ERR bad_command\n");
        }
    }

    if (wal_fd >= 0)
        close(wal_fd);
    return 0;
}
