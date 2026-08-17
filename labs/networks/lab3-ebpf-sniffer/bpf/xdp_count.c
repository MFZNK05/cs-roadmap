/*
 * lab3-ebpf-sniffer, part B: XDP per-protocol packet counter.
 *
 * Build:  clang -O2 -g -target bpf -c xdp_count.c -o xdp_count.o
 * Attach: sudo ip link set dev lo xdpgeneric obj xdp_count.o sec xdp
 * Read:   sudo bpftool map dump name proto_count
 * Detach: sudo ip link set dev lo xdpgeneric off
 *
 * Needs libbpf headers (Ubuntu: apt install libbpf-dev).
 *
 * The program is COMPLETE as a minimal counter. Your exercise:
 *   1. Read it until every line is obvious (bounds checks are the
 *      verifier's price of admission; Learning eBPF ch 6).
 *   2. Extend: key the map by (protocol, tcp dest port) so you can see
 *      per-port traffic. You will need to parse the TCP header the same
 *      way the IP header is parsed here, bounds check included.
 */

#include <linux/bpf.h>
#include <linux/if_ether.h>
#include <linux/ip.h>
#include <linux/in.h>
#include <bpf/bpf_helpers.h>
#include <bpf/bpf_endian.h>

struct {
    __uint(type, BPF_MAP_TYPE_HASH);
    __uint(max_entries, 256);
    __type(key, __u32);     /* IP protocol number (6=TCP, 17=UDP, ...) */
    __type(value, __u64);   /* packet count */
} proto_count SEC(".maps");

SEC("xdp")
int xdp_count_protos(struct xdp_md *ctx)
{
    void *data     = (void *)(long)ctx->data;
    void *data_end = (void *)(long)ctx->data_end;

    /* Ethernet header, bounds checked or the verifier rejects us. */
    struct ethhdr *eth = data;
    if ((void *)(eth + 1) > data_end)
        return XDP_PASS;

    if (eth->h_proto != bpf_htons(ETH_P_IP))
        return XDP_PASS;

    struct iphdr *ip = (void *)(eth + 1);
    if ((void *)(ip + 1) > data_end)
        return XDP_PASS;

    __u32 key = ip->protocol;
    __u64 *count = bpf_map_lookup_elem(&proto_count, &key);
    if (count) {
        __sync_fetch_and_add(count, 1);
    } else {
        __u64 one = 1;
        bpf_map_update_elem(&proto_count, &key, &one, BPF_ANY);
    }

    /* Observe only, never drop. */
    return XDP_PASS;
}

char LICENSE[] SEC("license") = "GPL";
