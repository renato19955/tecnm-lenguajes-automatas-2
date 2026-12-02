CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2

all: mini

mini: mini.c
	$(CC) $(CFLAGS) -o $@ $<

test-hito2: mini
	python3 tests/test_hito2.py

clean:
	rm -f mini mini.exe

.PHONY: all test-hito2 clean
