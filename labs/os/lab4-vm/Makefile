CC      := gcc
CFLAGS  := -Wall -Wextra -g -O2

BINS := mmap_measure stride_bench

all: $(BINS)

mmap_measure: mmap_measure.c
	$(CC) $(CFLAGS) -o $@ $<

stride_bench: stride_bench.c
	$(CC) $(CFLAGS) -o $@ $<

test: all
	./tests/run_tests.sh

clean:
	rm -f $(BINS) mmap_testfile stride.csv

.PHONY: all test clean
