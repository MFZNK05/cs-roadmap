CC      = cc
CFLAGS  = -Wall -Wextra -O2 -g
CLANG   = clang

all: sniffer_raw

sniffer_raw: sniffer_raw.c
	$(CC) $(CFLAGS) -o $@ $<

# Part B object. Needs libbpf-dev for bpf/bpf_helpers.h.
bpf: bpf/xdp_count.o

bpf/xdp_count.o: bpf/xdp_count.c
	$(CLANG) -O2 -g -target bpf -c $< -o $@

test: all
	./tests/traffic_check.sh

clean:
	rm -f sniffer_raw bpf/xdp_count.o

.PHONY: all bpf test clean
