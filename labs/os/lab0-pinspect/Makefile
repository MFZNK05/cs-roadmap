CC      = gcc
CFLAGS  = -Wall -Wextra -g

all: pinspect cowdemo

pinspect: pinspect.c
	$(CC) $(CFLAGS) -o $@ $<

cowdemo: cowdemo.c
	$(CC) $(CFLAGS) -o $@ $<

test: all
	tests/test.sh

clean:
	rm -f pinspect cowdemo

.PHONY: all test clean
