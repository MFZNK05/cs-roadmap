/*
 * lab3-ebpf-sniffer, part A: raw AF_PACKET sniffer.
 *
 * Build: make
 * Run:   sudo ./sniffer_raw [-c N]
 *
 * Prints one line per TCP/UDP packet:
 *   1.2.3.4:443 -> 5.6.7.8:51234 proto=TCP len=1500 flags=[A]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <linux/if_ether.h>
#include <linux/ip.h>
#include <linux/tcp.h>
#include <linux/udp.h>

#define SNAPLEN 65536

static volatile sig_atomic_t stop;

static unsigned long n_total, n_tcp, n_udp, n_other;

static void on_sigint(int sig)
{
    (void)sig;
    stop = 1;
}

/* TODO: parse one frame.
 *
 * Layout: [ethhdr][iphdr (ihl*4 bytes!)][tcphdr or udphdr][payload]
 *
 * Steps:
 *   1. len < sizeof(struct ethhdr) -> return.
 *   2. eth = (struct ethhdr *)buf; if ntohs(eth->h_proto) != ETH_P_IP,
 *      count as other, return.
 *   3. ip = (struct iphdr *)(buf + sizeof(struct ethhdr));
 *      bounds-check before touching it. Header length = ip->ihl * 4.
 *   4. Convert addresses with inet_ntop(AF_INET, &ip->saddr, ...).
 *   5. ip->protocol == IPPROTO_TCP: tcphdr starts at
 *      buf + sizeof(ethhdr) + ip->ihl * 4. Print 5-tuple + flags
 *      (t->syn, t->ack, t->fin, t->rst, t->psh). ntohs the ports.
 *   6. IPPROTO_UDP: same idea with udphdr.
 *   7. Anything else: count as other.
 */
static void handle_frame(const unsigned char *buf, ssize_t len)
{
    (void)buf; (void)len;
    n_total++;

    /* TODO */
    n_other++;
}

int main(int argc, char **argv)
{
    long limit = -1;   /* -c N: stop after N frames */
    int opt;
    while ((opt = getopt(argc, argv, "c:")) != -1) {
        if (opt == 'c')
            limit = atol(optarg);
        else {
            fprintf(stderr, "usage: %s [-c N]\n", argv[0]);
            return 2;
        }
    }

    signal(SIGINT, on_sigint);

    int fd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (fd < 0) {
        perror("socket(AF_PACKET) (need root / CAP_NET_RAW)");
        return 1;
    }

    unsigned char *buf = malloc(SNAPLEN);
    if (!buf) {
        perror("malloc");
        return 1;
    }

    while (!stop && (limit < 0 || (long)n_total < limit)) {
        ssize_t n = recvfrom(fd, buf, SNAPLEN, 0, NULL, NULL);
        if (n < 0) {
            if (stop)
                break;
            perror("recvfrom");
            break;
        }
        handle_frame(buf, n);
    }

    fprintf(stderr, "\ntotal=%lu tcp=%lu udp=%lu other=%lu\n",
            n_total, n_tcp, n_udp, n_other);

    free(buf);
    close(fd);
    return 0;
}
