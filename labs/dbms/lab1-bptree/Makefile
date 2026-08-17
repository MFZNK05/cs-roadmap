CC      = cc
CFLAGS  = -Wall -Wextra -O2 -g

all: test_bptree

test_bptree: test_bptree.c bptree.c bptree.h
	$(CC) $(CFLAGS) -o $@ test_bptree.c bptree.c

test: all
	./test_bptree

valgrind: all
	valgrind --leak-check=full --error-exitcode=1 ./test_bptree

clean:
	rm -f test_bptree

.PHONY: all test valgrind clean
