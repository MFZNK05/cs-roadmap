CC      = cc
CFLAGS  = -Wall -Wextra -O2 -g

all: server

server: server.c parser.c http.h
	$(CC) $(CFLAGS) -o $@ server.c parser.c

test: all
	./tests/test_http.sh

clean:
	rm -f server

.PHONY: all test clean
