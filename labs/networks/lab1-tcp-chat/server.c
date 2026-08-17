/*
 * lab1-tcp-chat: server skeleton
 *
 * Milestone 1: blocking echo server (replace the marked section).
 * Milestone 2: epoll multi-client broadcast chat.
 * Milestone 3: partial read/write robustness.
 *
 * Build: make
 * Run:   ./server
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/socket.h>
#include <sys/epoll.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT        5555
#define BACKLOG     16
#define MAX_CLIENTS 64
#define MAX_EVENTS  64
#define NICK_MAX    32
#define LINE_MAX_   1024

struct client {
    int  fd;                    /* -1 = slot free */
    char nick[NICK_MAX];
    int  has_nick;              /* 0 until first line received */
    char inbuf[LINE_MAX_];      /* accumulate partial reads here (milestone 3) */
    size_t inlen;
};

static struct client clients[MAX_CLIENTS];

static void die(const char *msg)
{
    perror(msg);
    exit(1);
}

/* Create, bind and listen. Returns listening fd. */
static int make_listener(void)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0)
        die("socket");

    int yes = 1;
    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) < 0)
        die("setsockopt");

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(PORT);

    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0)
        die("bind");
    if (listen(fd, BACKLOG) < 0)
        die("listen");

    return fd;
}

/* Set O_NONBLOCK on fd (needed for milestone 2). */
static int set_nonblocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags < 0)
        return -1;
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

/* TODO (milestone 2): find a free slot in clients[], init it, return pointer.
 * Return NULL if server is full. */
static struct client *client_add(int fd)
{
    (void)fd;
    /* TODO */
    return NULL;
}

/* TODO (milestone 2): close fd, mark slot free, announce "* nick left". */
static void client_remove(struct client *c)
{
    (void)c;
    /* TODO */
}

/* TODO (milestone 2): send `len` bytes of `msg` to every connected client
 * except `except` (pass NULL to send to everyone).
 * TODO (milestone 3): handle partial sends properly. */
static void broadcast(const char *msg, size_t len, struct client *except)
{
    (void)msg; (void)len; (void)except;
    /* TODO */
}

/* TODO (milestone 2/3): read available bytes from c->fd into c->inbuf,
 * split into newline-terminated lines, and for each complete line:
 *   - if !c->has_nick: treat the line as the nickname, announce join
 *   - else: broadcast "nick: line"
 * Return -1 if the client disconnected (read returned 0) or errored. */
static int handle_client_input(struct client *c)
{
    (void)c;
    /* TODO */
    return -1;
}

int main(void)
{
    signal(SIGPIPE, SIG_IGN);   /* don't die writing to a closed socket */

    for (int i = 0; i < MAX_CLIENTS; i++)
        clients[i].fd = -1;

    int listen_fd = make_listener();
    printf("listening on port %d\n", PORT);

    /* ------------------------------------------------------------------
     * MILESTONE 1 (do this first, then delete it):
     * blocking echo loop. accept one client, echo until it disconnects,
     * loop back to accept.
     *
     * TODO: implement:
     *   for (;;) {
     *       int cfd = accept(listen_fd, NULL, NULL);
     *       ... read/write loop ...
     *       close(cfd);
     *   }
     * ------------------------------------------------------------------ */

    /* ------------------------------------------------------------------
     * MILESTONE 2: epoll event loop.
     *
     * TODO:
     *   1. int ep = epoll_create1(0);
     *   2. register listen_fd with EPOLLIN
     *   3. loop: n = epoll_wait(ep, events, MAX_EVENTS, -1)
     *      for each event:
     *        - listen_fd readable  -> accept, set_nonblocking, client_add,
     *                                 register new fd with EPOLLIN
     *        - client fd readable  -> handle_client_input; on -1,
     *                                 epoll_ctl(DEL) + client_remove
     * ------------------------------------------------------------------ */

    (void)set_nonblocking;      /* remove once used */
    (void)client_add;
    (void)client_remove;
    (void)broadcast;
    (void)handle_client_input;

    fprintf(stderr, "server: not implemented yet (see TODOs in server.c)\n");
    close(listen_fd);
    return 1;
}
