CC      := gcc
CFLAGS  := -Wall -Wextra -g -O2 -pthread

all: bounded_buffer stress_test

bounded_buffer: bounded_buffer.c
	$(CC) $(CFLAGS) -o $@ $<

stress_test: stress_test.c threadpool.c threadpool.h
	$(CC) $(CFLAGS) -o $@ stress_test.c threadpool.c

# ThreadSanitizer builds: run these until they are silent.
tsan: bounded_buffer_tsan stress_test_tsan

bounded_buffer_tsan: bounded_buffer.c
	$(CC) $(CFLAGS) -fsanitize=thread -o $@ $<

stress_test_tsan: stress_test.c threadpool.c threadpool.h
	$(CC) $(CFLAGS) -fsanitize=thread -o $@ stress_test.c threadpool.c

test: all tsan
	./tests/run_stress.sh

clean:
	rm -f bounded_buffer stress_test bounded_buffer_tsan stress_test_tsan

.PHONY: all tsan test clean
