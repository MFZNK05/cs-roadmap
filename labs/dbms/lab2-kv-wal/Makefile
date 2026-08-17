CC      = cc
CFLAGS  = -Wall -Wextra -O2 -g

all: kv

kv: kv.c wal.h
	$(CC) $(CFLAGS) -o $@ kv.c

test: all
	./tests/crash_test.sh

clean:
	rm -f kv kv.wal kv.wal.new

.PHONY: all test clean
