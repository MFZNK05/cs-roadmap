CC     = gcc
CFLAGS = -Wall -Wextra -g

all: mysh

mysh: mysh.c
	$(CC) $(CFLAGS) -o $@ $<

test: all
	tests/run_tests.sh
	tests/test_zombies.sh

clean:
	rm -f mysh

.PHONY: all test clean
