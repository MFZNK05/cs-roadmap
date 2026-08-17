/*
 * lab2-kv-wal: WAL record format + CRC32.
 *
 * On-disk format, little-endian, one record after another:
 *
 *   +----------+----------+----------+----------------+------------------+
 *   | crc32    | op       | klen     | vlen           | key bytes        |
 *   | uint32   | uint8    | uint16   | uint16         | klen bytes       |
 *   +----------+----------+----------+----------------+------------------+
 *   | value bytes (vlen bytes; vlen == 0 for DEL)                        |
 *   +---------------------------------------------------------------------+
 *
 *   op: 1 = SET, 2 = DEL
 *   crc32 covers everything AFTER the crc field (op, klen, vlen, key, value).
 *
 * Replay stops at the first record whose header does not fit, whose
 * lengths are out of bounds (>KV_MAX), whose payload is truncated, or
 * whose CRC does not match. That point is the torn tail: truncate there.
 */

#ifndef WAL_H
#define WAL_H

#include <stdint.h>
#include <stddef.h>

#define KV_MAX     256   /* max key/value length in bytes */
#define WAL_OP_SET 1
#define WAL_OP_DEL 2

#define WAL_FILE   "kv.wal"

struct wal_hdr {
    uint32_t crc;
    uint8_t  op;
    uint16_t klen;
    uint16_t vlen;
} __attribute__((packed));

/* Plain-table CRC32 (IEEE, same polynomial as zlib). Small and slow,
 * fine for this lab. COMPLETE, do not modify. */
static inline uint32_t crc32_buf(const void *data, size_t len, uint32_t seed)
{
    const uint8_t *p = data;
    uint32_t crc = ~seed;
    while (len--) {
        crc ^= *p++;
        for (int i = 0; i < 8; i++)
            crc = (crc >> 1) ^ (0xEDB88320u & (~(crc & 1) + 1));
    }
    return ~crc;
}

#endif /* WAL_H */
