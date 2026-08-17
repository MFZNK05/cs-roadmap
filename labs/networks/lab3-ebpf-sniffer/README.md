# Lab 3: Packet Sniffer, Twice

## Goal

Capture and decode live packets two different ways:

- Part A: userspace, a raw `AF_PACKET` socket. You get every frame the kernel sees and parse Ethernet, IP and TCP headers yourself.
- Part B: in-kernel, eBPF. Same visibility, but the filtering and counting run inside the kernel with no copy of every packet to userspace.

Doing both makes the eBPF value proposition concrete: part A copies every packet across the kernel boundary and parses it in your process; part B parses in the kernel and only sends aggregates or samples up. This is exactly the design space nisb-inspect lives in, so this lab doubles as job onboarding.

## Background reading

- Part A: `man 7 packet`, `man 7 raw`; TLPI ch 58-61 for the socket plumbing mindset; header layouts in `/usr/include/linux/if_ether.h`, `ip.h`, `tcp.h`
- Part B: Learning eBPF (Liz Rice), ch 1-3 (concepts, first programs), ch 7-8 (networking: XDP and TC hooks)
- Stevens Vol 1: IP and TCP header chapters, keep open while decoding bytes

## Permissions note

Both parts need elevated privileges. Raw sockets need `CAP_NET_RAW`; loading eBPF needs `CAP_BPF`/`CAP_NET_ADMIN` (or root). Simplest: run with `sudo`. Do this on your own machine only.

## Spec

### Part A: raw socket sniffer

Complete `sniffer_raw.c`:

- Open `socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL))`
- Loop on `recvfrom`, for each frame:
  - parse `struct ethhdr`; skip non-IPv4 (`h_proto != ETH_P_IP`)
  - parse `struct iphdr` (careful: `ihl` is in 4-byte words, options exist)
  - if protocol is TCP, parse `struct tcphdr` and print the 5-tuple:
    `src_ip:src_port -> dst_ip:dst_port proto=TCP len=N flags=[S/A/F/R...]`
  - if UDP, print the equivalent UDP line
- `-c N` flag: exit after N packets (the test script uses it)
- Print a summary on exit: packets seen, TCP count, UDP count, other count

### Part B: eBPF

Two steps, easy then real:

1. bpftrace one-liners first (no build system, instant feedback):
   ```
   sudo bpftrace -e 'kprobe:tcp_connect { printf("%s pid=%d\n", comm, pid); }'
   sudo bpftrace -e 'tracepoint:net:netif_receive_skb { @pkts[str(args->name)] = count(); }'
   ```
   Run each, generate traffic with curl, read the output, understand every token in those programs.

2. Compile and attach the skeleton in `bpf/xdp_count.c`: an XDP program that counts packets per IP protocol in a BPF map. Attach with `ip link` or `bpftool`, generate traffic, dump the map:
   ```
   clang -O2 -g -target bpf -c bpf/xdp_count.c -o bpf/xdp_count.o
   sudo ip link set dev lo xdpgeneric obj bpf/xdp_count.o sec xdp
   sudo bpftool map dump name proto_count
   sudo ip link set dev lo xdpgeneric off
   ```
   Extend it: add TCP destination port to the map key, re-run, observe per-port counts.

### Compare (write 10 lines in NOTES.md)

Run part A and part B while `curl`-ing a busy page. Compare: where does parsing happen, what crosses the kernel/user boundary, what happens to each design at 10 Gbps. Answer: why does nisb-inspect want the eBPF shape?

## Done when

- [ ] `sudo ./sniffer_raw -c 20` during a `curl http://example.com` shows the TCP handshake 5-tuples with sane ports and flags
- [ ] Summary counters match what you captured
- [ ] Both bpftrace one-liners run and you can explain every token
- [ ] XDP counter loads, counts, unloads cleanly; per-protocol numbers move when you generate TCP vs DNS (UDP) traffic
- [ ] NOTES.md comparison written

## Hints

- Byte order: everything multi-byte coming off the wire is big-endian. `ntohs` for ports and `h_proto`, `ntohl` where needed. Print IPs with `inet_ntop`.
- IP header length is `iphdr->ihl * 4` bytes; the TCP header starts after that, not after `sizeof(struct iphdr)`.
- TCP flags live in the `tcphdr` bitfields (`syn`, `ack`, `fin`, `rst`, `psh`).
- Verify your output against truth: run `sudo tcpdump -i any -n tcp` next to your sniffer; the 5-tuples must match.
- XDP on loopback needs `xdpgeneric` mode (driver mode is for real NICs).
- If the BPF verifier rejects your program, read its complaint bottom-up; it names the exact instruction. Learning eBPF ch 6 covers the common rejections.
