
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -O2
PYTHON = python3

SRC := $(wildcard src/*.c)
HDR := $(wildcard src/*.h)
BIN := lenguajito

ifeq ($(OS),Windows_NT)
BIN := lenguajito.exe
RM = del /Q
else
RM = rm -f
endif

.PHONY: all test test-hito1 test-hito2 test-hito3 test-hito4 clean

all: $(BIN)

$(BIN): $(SRC) $(HDR)
	$(CC) $(CFLAGS) -o $@ $(SRC)

test: $(BIN)
	$(PYTHON) tests/run.py

test-hito1: $(BIN)
	$(PYTHON) tests/run.py --hito1

test-hito2: $(BIN)
	$(PYTHON) tests/run.py --hito2

test-hito3: $(BIN)
	$(PYTHON) tests/run.py --hito3

test-hito4: $(BIN)
	$(PYTHON) tests/run.py --hito4

clean:
	-$(RM) $(BIN)
