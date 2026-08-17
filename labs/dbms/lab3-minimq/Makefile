CC      = gcc
CFLAGS  = -Wall -Wextra -g

all: minimq

minimq: mq.c
	$(CC) $(CFLAGS) -o $@ $^

test: minimq
	./tests/crash_redelivery.sh

clean:
	rm -f minimq
	rm -rf tests/tmpdata

.PHONY: all test clean
