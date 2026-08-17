# Lab 1: TCP Chat Server

## Goal

Build a multi-client chat server in C using `epoll`. One process, one thread, no thread-per-connection. Every message a client sends is broadcast to all other connected clients. By the end you will understand the full lifecycle of a TCP socket (create, bind, listen, accept, read, write, close) and the event-driven I/O model that real servers (nginx, redis) use.

## Background reading

Read these before or alongside the lab:

- Beej's Guide to Network Programming: sections 5 (System Calls or Bust) and 6 (Client-Server Background). Free at https://beej.us/guide/bgnet/
- The Linux Programming Interface (Kerrisk): ch 56-59 (sockets), ch 63 (alternative I/O models, the epoll section)
- `man 7 epoll`, `man 2 epoll_ctl`, `man 2 accept`, `man 2 send`
- Optional depth: Stevens, TCP/IP Illustrated Vol 1, connection establishment chapter. Run `tcpdump -i lo port 5555` while your server runs and watch the three-way handshake for real.

## Spec

### Milestone 1: blocking echo server (breadth-pass artifact, ~2 hours)

Single client at a time. Accept a connection, read bytes, write the same bytes back, loop until the client disconnects, then accept the next client.

Requirements:
- Listens on TCP port 5555 (make it a `#define`)
- Echoes exactly what it receives
- Handles client disconnect cleanly (read returning 0) and goes back to `accept`
- Sets `SO_REUSEADDR` so restarting the server does not fail with "Address already in use"

Verify: `./server` in one terminal, `nc localhost 5555` in another, type lines, see them echoed. Kill nc, connect again, still works.

### Milestone 2: epoll multi-client broadcast chat

Convert to `epoll`. Many simultaneous clients. First line a client sends is its nickname. Every subsequent line is broadcast to all OTHER clients as `nick: message`.

Requirements:
- `epoll_wait` event loop, listening socket and all client sockets registered
- Non-blocking client sockets (`fcntl` with `O_NONBLOCK`)
- Track per-client state (fd, nickname, registered-or-not) in a simple array or list
- Join and leave announcements broadcast to everyone (`* alice joined`, `* alice left`)
- No crash when a client disconnects mid-session

Verify: three `nc` sessions, messages from one appear in the other two, not echoed back to sender.

### Milestone 3: robustness

- Partial writes: `send` can write fewer bytes than asked. Buffer the remainder per client and register interest in `EPOLLOUT` until drained. At minimum, implement a `send_all` loop and document why it can still block a single-threaded server; the full per-client output buffer is the honest fix.
- Partial reads: TCP is a byte stream, not a message stream. A single `read` may contain half a line or three lines. Accumulate into a per-client input buffer and only process complete newline-terminated lines.
- Ignore `SIGPIPE` (or use `MSG_NOSIGNAL`) so a write to a dead client does not kill the server.
- Cap nickname and line length; reject oversized input without crashing.

## Done when

- [ ] Milestone 1 verified manually with nc
- [ ] `tests/test_chat.sh` passes (builds, spawns server plus 3 clients, checks broadcast)
- [ ] Sending a 10 KB single line does not crash or corrupt framing
- [ ] `kill -9` on one client leaves the other clients working
- [ ] You can explain: why epoll over one-thread-per-client, what EPOLLIN vs EPOLLOUT mean, what read returning 0 means

## Hints

- Order of setup: `socket`, `setsockopt(SO_REUSEADDR)`, `bind`, `listen`, then epoll.
- `epoll_event.data.fd` is the usual way to know which fd fired. If you need more per-connection state, store an index into your clients array instead, or keep a `fd -> client` lookup table indexed by fd (fds are small integers).
- When the LISTENING fd is readable, that means `accept` will not block. When a CLIENT fd is readable, `read` will not block.
- Broadcast is just a for-loop over connected clients, skipping the sender.
- Handle `EAGAIN`/`EWOULDBLOCK` from read on non-blocking sockets: it just means "no more data right now".
- Debug with `strace -f ./server` to see every syscall your loop makes.
