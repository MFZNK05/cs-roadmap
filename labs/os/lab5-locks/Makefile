CC      := gcc
CFLAGS  := -Wall -Wextra -g -O2 -pthread

all: bench fs_demo

bench: bench.c spinlock.c ticketlock.c futexlock.c locks.h
	$(CC) $(CFLAGS) -o $@ bench.c spinlock.c ticketlock.c futexlock.c

fs_demo: fs_demo.c
	$(CC) $(CFLAGS) -o $@ $<

test: all
	./tests/check_correctness.sh

clean:
	rm -f bench fs_demo

.PHONY: all test clean
