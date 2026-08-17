# Phase 8: Networks Depth (weeks 17-19)

**Goal:** TCP mechanics for real (state machine, retransmission, congestion), epoll server craft, packet-level visibility incl. eBPF (feeds nisb-inspect work directly).

## Books

| Have? | Book | Use |
|---|---|---|
| yes | Stevens, TCP/IP Illustrated Vol 1 | primary. Link/IP/ARP/ICMP/UDP chapters fast; TCP chapters slow (connection mgmt, interactive + bulk data flow, timeout/retransmit, slow start + congestion avoidance) |
| yes | Rice, Learning eBPF | ch 1-8 |
| TLPI (from P6) | Kerrisk | sockets ch 56-61 |
| shelf | Gregg ch 10 (network) | reference |

Rule while reading Stevens: every TCP chapter gets a live tcpdump/Wireshark session reproducing what the chapter shows. Stevens without captures is half the book.

## Plan

Week 17: Stevens ARP/IP/ICMP/UDP fast + TCP connection establishment/termination + state machine. Capture and annotate: handshake, simultaneous close, TIME_WAIT. Why TIME_WAIT exists, what SO_REUSEADDR does.
- Lab: `labs/networks/lab1-tcp-chat` full (epoll milestones)

Week 18: Stevens sliding window, timeout/retransmission (RTO, Karn), slow start + congestion avoidance. Watch cwnd behavior with `ss -ti` during a big transfer, throttle with tc to force retransmits.
- Lab: `labs/networks/lab2-http-server`

Week 19: eBPF. Rice ch 1-8: maps, XDP, tc, tracepoints. Modern extras survey: QUIC/HTTP3 shape, TLS 1.3 handshake.
- Lab: `labs/networks/lab3-ebpf-sniffer` (raw socket part A, eBPF part B)

Stretch (only if ahead): Stanford CS144 lab, build TCP over UDP. https://cs144.github.io

## Done when

- [ ] Can draw TCP state machine from memory incl. TIME_WAIT reasoning
- [ ] Can explain RTO calculation and fast retransmit vs timeout
- [ ] Can explain slow start vs congestion avoidance with a cwnd graph
- [ ] Chat server handles 100 clients on one thread, clean partial writes
- [ ] HTTP server passes curl test suite + load test
- [ ] Sniffer prints 5-tuples both via raw socket and eBPF
