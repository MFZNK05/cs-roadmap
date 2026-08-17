/* lab3-minimq: single-node message queue on an append-only log.
 *
 * Build: make
 * Run:   ./minimq <datadir>
 *
 * Protocol (stdin/stdout, one command per line):
 *   PUB <topic> <payload>        -> OFFSET <n>      (after fsync)
 *   SUB <topic> <group>          -> OK
 *   FETCH <topic> <group>        -> MSG <off> <payload> | EMPTY
 *   ACK <topic> <group> <offset> -> OK | ERR
 *   STATS <topic>                -> STATS <log_bytes> <group>=<committed> ...
 *
 * Reuse the record format + crc32 from ../lab2-kv-wal/wal.h.
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 4096

/* TODO(m1): in-memory topic: growable array of messages, per-group next/committed offsets */

/* TODO(m2): log persistence
 *   - open <datadir>/<topic>.log O_APPEND|O_CREAT
 *   - append length-prefixed record + crc32, fsync BEFORE replying OFFSET
 *   - on startup scan log, stop at first bad crc (torn tail), truncate there
 */

/* TODO(m3): consumer groups
 *   - <datadir>/<topic>.<group>.offset holds committed offset
 *   - update via write-temp + rename() (atomic replace; explain why in NOTES.md)
 *   - FETCH returns first message with offset > committed that this group
 *     hasn't fetched-without-ack yet; ACK advances committed
 */

/* TODO(m4): redelivery
 *   - on restart, in-flight (fetched, unacked) state is gone by design:
 *     everything above committed offset is redeliverable. Demonstrate. */

static void handle_line(char *line) {
    (void)line;
    /* TODO: parse command, dispatch */
    printf("ERR not implemented\n");
    fflush(stdout);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s <datadir>\n", argv[0]);
        return 1;
    }
    /* TODO(m2): recover state from <datadir> here */

    char line[MAX_LINE];
    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0') continue;
        handle_line(line);
    }
    return 0;
}
