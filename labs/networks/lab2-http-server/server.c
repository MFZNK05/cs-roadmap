/*
 * lab2-http-server: server skeleton.
 *
 * Milestone 2: blocking file serving (one connection at a time is fine).
 * Milestone 3: keep-alive.
 * Milestone 4: epoll concurrency (port your lab1 loop).
 *
 * Usage: ./server [docroot]     (default docroot: tests/www)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <netinet/in.h>

#include "http.h"

#define PORT     8080
#define BACKLOG  64
#define INBUF_SZ 8192

static const char *docroot = "tests/www";

static void die(const char *msg) { perror(msg); exit(1); }

static int make_listener(void)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) die("socket");
    int yes = 1;
    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) < 0)
        die("setsockopt");
    struct sockaddr_in a;
    memset(&a, 0, sizeof(a));
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_ANY);
    a.sin_port = htons(PORT);
    if (bind(fd, (struct sockaddr *)&a, sizeof(a)) < 0) die("bind");
    if (listen(fd, BACKLOG) < 0) die("listen");
    return fd;
}

/* TODO (milestone 2): map file extension to Content-Type.
 * .html -> text/html, .css -> text/css, .js -> text/javascript,
 * .txt -> text/plain, .png -> image/png, .jpg/.jpeg -> image/jpeg,
 * everything else -> application/octet-stream. */
static const char *content_type_for(const char *path)
{
    (void)path;
    /* TODO */
    return "application/octet-stream";
}

/* TODO (milestone 2): write a full response.
 * status_line example: "200 OK". body may be NULL when body_len == 0.
 * Must emit Content-Length and Content-Type headers, plus
 * "Connection: close" or "keep-alive" as decided by the caller. */
static int send_response(int fd, const char *status_line,
                         const char *ctype, const char *body,
                         size_t body_len, int keep_alive)
{
    (void)fd; (void)status_line; (void)ctype;
    (void)body; (void)body_len; (void)keep_alive;
    /* TODO */
    return -1;
}

/* TODO (milestone 2): resolve req->target under docroot and serve it.
 *  - "/" means "/index.html"
 *  - reject targets containing ".." (path traversal) -> 400
 *  - missing file -> 404 with a small html body
 *  - otherwise stat() for size, read the file, send 200
 * Returns 0 if the connection may continue (keep-alive), -1 to close. */
static int serve_file(int fd, const struct http_request *req, int keep_alive)
{
    (void)fd; (void)req; (void)keep_alive;
    /* TODO */
    return -1;
}

/* Handle one connection for its whole lifetime (milestones 2-3).
 * Loop: read into buffer, http_parse_request, dispatch.
 *  - HTTP_PARSE_INCOMPLETE -> keep reading (buffer full? -> 400, close)
 *  - HTTP_PARSE_BAD        -> 400, close
 *  - HTTP_PARSE_OK         -> non-GET? 405. else serve_file
 *    keep-alive decision: HTTP/1.1 default yes, unless
 *    Connection: close (http_get_header). After response, discard
 *    req.consumed bytes from the buffer and continue.
 */
static void handle_connection(int cfd)
{
    char buf[INBUF_SZ];
    size_t have = 0;
    (void)buf; (void)have;

    /* TODO (milestone 2/3) */

    close(cfd);
}

int main(int argc, char **argv)
{
    if (argc > 1)
        docroot = argv[1];
    signal(SIGPIPE, SIG_IGN);

    int lfd = make_listener();
    printf("serving %s on port %d\n", docroot, PORT);

    /* Milestones 2-3: blocking accept loop. */
    for (;;) {
        int cfd = accept(lfd, NULL, NULL);
        if (cfd < 0) {
            if (errno == EINTR)
                continue;
            die("accept");
        }
        handle_connection(cfd);
    }

    /* Milestone 4: replace the loop above with your epoll state machine. */

    (void)content_type_for;
    (void)send_response;
    (void)serve_file;
    return 0;
}
