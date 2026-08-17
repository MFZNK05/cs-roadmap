/*
 * lab1-tcp-chat: simple client (COMPLETE, no TODOs).
 *
 * Connects to localhost:5555, forwards stdin to the socket and socket
 * output to stdout using poll(2). Used by tests/test_chat.sh; also handy
 * for manual testing when you get bored of nc.
 *
 * Usage: ./client [port]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <poll.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define DEFAULT_PORT 5555

int main(int argc, char **argv)
{
    int port = (argc > 1) ? atoi(argv[1]) : DEFAULT_PORT;

    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) { perror("socket"); return 1; }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    if (inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr) != 1) {
        fprintf(stderr, "inet_pton failed\n");
        return 1;
    }

    if (connect(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        return 1;
    }

    struct pollfd pfds[2] = {
        { .fd = 0,  .events = POLLIN },   /* stdin  */
        { .fd = fd, .events = POLLIN },   /* socket */
    };

    char buf[4096];
    for (;;) {
        if (poll(pfds, 2, -1) < 0) { perror("poll"); break; }

        if (pfds[0].revents & (POLLIN | POLLHUP)) {
            ssize_t n = read(0, buf, sizeof(buf));
            if (n <= 0)
                break;                    /* stdin closed: exit */
            ssize_t off = 0;
            while (off < n) {
                ssize_t w = write(fd, buf + off, n - off);
                if (w <= 0) { perror("write"); goto out; }
                off += w;
            }
        }

        if (pfds[1].revents & (POLLIN | POLLHUP)) {
            ssize_t n = read(fd, buf, sizeof(buf));
            if (n <= 0)
                break;                    /* server closed connection */
            ssize_t off = 0;
            while (off < n) {
                ssize_t w = write(1, buf + off, n - off);
                if (w <= 0) goto out;
                off += w;
            }
        }
    }
out:
    close(fd);
    return 0;
}
