CC     = gcc
CFLAGS = -Wall -Wextra -g

all: libmymalloc.so tests/test_correctness

libmymalloc.so: mymalloc.c mymalloc.h
	$(CC) $(CFLAGS) -fPIC -shared -o $@ mymalloc.c

tests/test_correctness: tests/test_correctness.c mymalloc.c mymalloc.h
	$(CC) $(CFLAGS) -I. -o $@ tests/test_correctness.c mymalloc.c

test: all
	tests/test_correctness
	tests/ld_preload_test.sh

clean:
	rm -f libmymalloc.so tests/test_correctness

.PHONY: all test clean
