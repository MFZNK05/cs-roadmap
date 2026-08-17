# Phase 2: Networks Survey (weeks 3-4, breadth)

**Goal:** full stack map, application layer down to link. Layering fluency, protocol vocabulary, one real packet capture read.

## Books / resources

| Have? | Resource | Use |
|---|---|---|
| free | Kurose lectures: https://gaia.cs.umass.edu/kurose_ross/lectures.php | primary, ch 1-6 videos |
| free | Beej's Guide to Network Programming: https://beej.us/guide/bgnet | sockets hands-on |
| yes | Stevens, TCP/IP Illustrated Vol 1 | NOT this phase, saved for Phase 8 |
| yes (doc) | `~/Documents/cs-fundamentals-roadmap.md` CN part | revision layer |

## Plan

Week 3: Kurose ch 1-3 (internet overview, application layer: HTTP/DNS/SMTP, transport: UDP + TCP reliability/flow/congestion at concept level). Wireshark open alongside: capture one full HTTP fetch, identify DNS query, TCP handshake, GET, teardown.

Week 4: Kurose ch 4-6 (network layer: IP/forwarding/routing, link layer: ethernet/ARP/switching, plus wireless skim). Beej's guide core sections, then artifact.

Also survey level: TLS handshake shape, NAT, DHCP, HTTP/1.1 vs 2 vs 3 one-paragraph understanding each.

## Artifact

`labs/networks/lab1-tcp-chat` milestone 1 only: blocking single-client echo server + client. ~2 hr. Full lab returns in Phase 8.

## Done when

- [ ] Can narrate "what happens when you type a URL" hitting every layer, both directions
- [ ] Can read a Wireshark capture: handshake, seq/ack, FIN
- [ ] Can explain TCP vs UDP tradeoffs with one real example each
- [ ] Can explain what ARP, DHCP, DNS, NAT each solve in one sentence
- [ ] Echo server milestone works
