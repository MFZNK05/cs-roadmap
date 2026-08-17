# Lab 2: HTTP/1.1 Server From Scratch

## Goal

Write an HTTP/1.1 static file server in C, no libraries. Parse real HTTP off a socket, serve files with correct headers, support keep-alive, then make it concurrent with `epoll`. After this lab, "what happens when you type a URL" stops being a memorized answer: you will have implemented the server half of it.

## Background reading

- RFC 9112 (HTTP/1.1 message syntax): sections 2 and 3 are the parsing spec. https://www.rfc-editor.org/rfc/rfc9112
- RFC 9110 (HTTP semantics): skim status codes and header definitions. https://www.rfc-editor.org/rfc/rfc9110
- Stevens, TCP/IP Illustrated Vol 1: TCP bulk data flow chapter (watch your own server with `tcpdump -i lo port 8080` while curling)
- `man 2 sendfile` (optional optimization), `man 7 epoll`

## Spec

### Milestone 1: parse

Implement `http_parse_request` in `parser.c` (see `http.h` for the struct):

- Parse request line: method, target, version. Reject anything but `GET` with `405`, malformed lines with `400`.
- Parse headers into the fixed-size table in the struct (name, value; trim optional whitespace around the value).
- Detect end of headers (`\r\n\r\n`). The parser must say "incomplete, need more bytes" when the blank line has not arrived yet: TCP gives you the request in arbitrary chunks.
- Case-insensitive header names (`Connection`, `connection`, `CONNECTION` are the same header).

### Milestone 2: serve files (blocking, one client at a time is fine)

- Document root: `tests/www` (make it a CLI arg with that default)
- `GET /` serves `index.html`
- Correct `Content-Length` always; `Content-Type` from extension: `.html`, `.css`, `.js`, `.txt`, `.png`, `.jpg`, fallback `application/octet-stream`
- `404` with a small HTML body for missing files
- `400` for malformed requests, `405` for non-GET
- Security: reject any target containing `..` (path traversal). Try `curl --path-as-is localhost:8080/../../etc/passwd` and confirm you get `400` or `404`, not the file.

### Milestone 3: keep-alive

- HTTP/1.1 default: connection stays open after a response; loop back to parsing the next request on the same socket
- `Connection: close` (or HTTP/1.0 without `Connection: keep-alive`): respond then close
- Idle timeout ~5 s so dead clients do not hold fds forever
- Verify reuse: `curl -v http://localhost:8080/ http://localhost:8080/style.css` must show "Re-using existing connection".

### Milestone 4: epoll concurrency

- Port your lab1 epoll loop: non-blocking sockets, per-connection state machine (READING, WRITING, closing), per-connection input/output buffers
- Load test: `ab -n 1000 -c 50 http://localhost:8080/` (or `wrk -t2 -c50 -d5s`). Zero failed requests.

## Done when

- [ ] `tests/test_http.sh` passes (status codes, content-length, content-type, traversal block, keep-alive)
- [ ] `ab -n 1000 -c 50` completes with 0 failures
- [ ] `curl -v` output makes complete sense to you, every header line
- [ ] You can explain: why Content-Length matters for keep-alive, what happens without it, why a partial `read` cannot be treated as a full request

## Hints

- Parse into the struct BEFORE thinking about sockets. `parser.c` has no socket code; unit-test it by feeding it strings (write a tiny main or test with the harness pieces in `tests/`).
- Keep a per-connection buffer; append every `read` to it; try to parse; on "incomplete" just wait for more bytes. This is the same discipline as lab1 milestone 3.
- Response skeleton:
  `HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: N\r\n\r\n<body bytes>`
- `stat(2)` gives you the file size for Content-Length; `open` + loop of `read`/`write` is fine, `sendfile(2)` is the show-off version.
- 505 for versions you do not support is nicer than 400, but not required.
- Common bug: forgetting that header section ends with an EMPTY line, so the last header is followed by `\r\n\r\n` total. Off-by-two lives here.
