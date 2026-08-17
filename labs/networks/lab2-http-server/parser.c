/*
 * lab2-http-server: HTTP/1.1 request parser (milestone 1).
 *
 * No socket code in this file. Pure bytes-in, struct-out. That makes it
 * unit-testable: feed it strings, check the struct.
 */

#include <string.h>
#include <strings.h>   /* strncasecmp */
#include <stdio.h>

#include "http.h"

/*
 * TODO (milestone 1): implement.
 *
 * Plan:
 *   1. Find "\r\n\r\n" in buf[0..len). Not found -> HTTP_PARSE_INCOMPLETE.
 *   2. First line: METHOD SP TARGET SP VERSION "\r\n".
 *      - split on single spaces, exactly 3 tokens, else HTTP_PARSE_BAD
 *      - check each fits its buffer (else HTTP_PARSE_BAD; long target = 414
 *        in real servers, 400 is acceptable here)
 *   3. Each following line until the empty one: "Name: value\r\n".
 *      - split at the first ':', trim leading spaces/tabs of value
 *      - store into req->headers, bump req->nheaders
 *      - more than HTTP_MAX_HEADERS -> HTTP_PARSE_BAD
 *   4. req->consumed = offset just past the "\r\n\r\n".
 *   5. Return HTTP_PARSE_OK.
 *
 * Careful: buf is NOT necessarily NUL-terminated. Respect len.
 */
enum http_parse_result http_parse_request(const char *buf, size_t len,
                                          struct http_request *req)
{
    (void)buf; (void)len;
    memset(req, 0, sizeof(*req));

    /* TODO */

    return HTTP_PARSE_INCOMPLETE;
}

/*
 * TODO (milestone 1): case-insensitive lookup over req->headers.
 * Hint: strncasecmp / strcasecmp.
 */
const char *http_get_header(const struct http_request *req, const char *name)
{
    (void)req; (void)name;
    /* TODO */
    return NULL;
}
