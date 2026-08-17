CC      = cc
CFLAGS  = -Wall -Wextra -O2 -g

all: server client

server: server.c
	$(CC) $(CFLAGS) -o $@ $<

client: client.c
	$(CC) $(CFLAGS) -o $@ $<

test: all
	./tests/test_chat.sh

clean:
	rm -f server client

.PHONY: all test clean
