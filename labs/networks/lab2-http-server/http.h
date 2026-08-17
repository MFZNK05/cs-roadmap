/*
 * lab2-http-server: request structures and parser API.
 */

#ifndef HTTP_H
#define HTTP_H

#include <stddef.h>

#define HTTP_METHOD_MAX   8
#define HTTP_TARGET_MAX   1024
#define HTTP_VERSION_MAX  16
#define HTTP_MAX_HEADERS  32
#define HTTP_HDR_NAME_MAX 64
#define HTTP_HDR_VAL_MAX  256

struct http_header {
    char name[HTTP_HDR_NAME_MAX];
    char value[HTTP_HDR_VAL_MAX];
};

struct http_request {
    char method[HTTP_METHOD_MAX];       /* "GET" */
    char target[HTTP_TARGET_MAX];       /* "/index.html" */
    char version[HTTP_VERSION_MAX];     /* "HTTP/1.1" */
    struct http_header headers[HTTP_MAX_HEADERS];
    int  nheaders;
    size_t consumed;                    /* bytes of input the request used,
                                           incl. the blank line; lets the
                                           caller handle pipelined bytes */
};

enum http_parse_result {
    HTTP_PARSE_OK         = 0,   /* full request parsed into *req */
    HTTP_PARSE_INCOMPLETE = 1,   /* need more bytes, call again later */
    HTTP_PARSE_BAD        = 2,   /* malformed: respond 400 and close */
};

/*
 * Parse one request out of buf[0..len). Header section must terminate
 * with "\r\n\r\n". Does not touch sockets. Implemented in parser.c.
 */
enum http_parse_result http_parse_request(const char *buf, size_t len,
                                          struct http_request *req);

/*
 * Case-insensitive header lookup. Returns value or NULL.
 * Implemented in parser.c.
 */
const char *http_get_header(const struct http_request *req, const char *name);

#endif /* HTTP_H */
