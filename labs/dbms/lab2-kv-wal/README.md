# Lab 2: KV Store with Write-Ahead Log

## Goal

Build a persistent key-value store that survives `kill -9`. The design is the heart of every durable database: an in-memory hashtable for reads, an append-only write-ahead log (WAL) for durability, and replay-on-startup for recovery. When this lab's crash test passes 10/10, you understand the D in ACID at the syscall level.

## Background

- 15-445 logging and recovery lectures (WAL, ARIES intro; you are building the "force log before ack" core, not full ARIES)
- Your `cs-fundamentals-roadmap.md` DBMS recovery section
- `man 2 fsync`, `man 2 open` (O_APPEND), `man 2 write`
- Optional: Danga memcached protocol docs for how real stores frame commands (you will use a simpler protocol)

## Protocol

Commands on stdin, replies on stdout (one per line). Stdin is fine; a socket adds nothing pedagogically here. Format:

```
SET <key> <value>     -> OK        (only after the record is fsync'd)
GET <key>             -> VALUE <value>   or   NOT_FOUND
DEL <key>             -> OK        or   NOT_FOUND
QUIT                  -> (exit 0)
```

Keys and values: non-empty, no spaces, max 256 bytes each. Anything malformed: `ERR <reason>`.

## Spec

### Milestone 1: in-memory only

Hashtable (write your own chaining table or reuse one you trust) plus the command loop. All commands work; nothing survives restart. `kv.c` already parses commands; fill in the table.

### Milestone 2: WAL append

- Open `kv.wal` with `O_CREAT | O_APPEND | O_RDWR` at startup
- Every SET and DEL appends one record BEFORE mutating the hashtable and BEFORE printing OK
- `fsync` after the append, then ack. This ordering is the entire durability guarantee: if OK was printed, the record is on disk.
- Record format is specified in `wal.h`: length-prefixed binary with a CRC per record. Text works too, but binary + checksum teaches the torn-write lesson properly.

### Milestone 3: recovery

- On startup, if `kv.wal` exists: read records sequentially, apply each SET/DEL to the hashtable, stop at the first corrupt or truncated record (that is the torn tail from the crash; discard it)
- After replay, truncate the file to the last valid record boundary so the torn tail does not confuse the next run
- The store must behave as if every acked write happened and every unacked write may or may not have happened

### Milestone 4 (stretch): compaction

The log grows forever; a key SET 1000 times occupies 1000 records. Compact: write a snapshot of the live table to `kv.wal.new`, fsync it, `rename` over the old log (rename is the atomic commit), continue appending. Trigger by size threshold or a `COMPACT` command.

## Crash-test methodology

`tests/crash_test.sh` automates this loop 10 times:

1. Start the store, feed it a scripted workload of SETs (keys `k0..k199`, values encode the sequence number), capturing which writes were ACKED
2. `kill -9` the process at a random moment mid-workload
3. Restart the store
4. Every key that was ACKED before the kill must return the correct value. Keys never acked may be present or absent; both are legal. Wrong VALUES or missing ACKED keys are failures.

This is the exact contract real databases make: acknowledged means durable, in-flight means undefined.

## Done when

- [ ] `make test` (crash test) passes 10/10 runs
- [ ] `printf 'SET a 1\nGET a\nQUIT\n' | ./kv` works interactively
- [ ] You can explain: why fsync before ack (not after), what a torn write is and how the CRC catches it, why rename is the atomic switch in compaction, what changes if you fsync every 100 records instead of every record (group commit, and what you lose)

## Hints

- `write` then `fsync` then `printf("OK")`, in that order, no exceptions. Buffered stdio can betray you: `fflush(stdout)` after every reply, or set line buffering.
- Torn writes: `kill -9` between the two halves of a record's `write` leaves a partial record at the file tail. Your CRC check finds it during replay. To SEE one, kill enough times; the test's random kill point produces them.
- CRC32 is provided in `wal.h` as a small function so you do not need zlib.
- Keep replay dumb: read header, validate length bounds, read payload, check CRC, apply, advance. Any check fails: stop, truncate to the offset where the last good record ended.
- `ftruncate` + `lseek` to the valid end before resuming appends.
- Compaction rename trick: `kv.wal.new` must be fully fsync'd (file AND containing directory: `fsync(dirfd)`) before rename, else a crash can leave you with neither log. This directory-fsync subtlety is a classic real-world bug (look up "fsyncgate" when curious).
