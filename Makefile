# Compiler configuration
CC = gcc

# Compiler flags
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g

# MySQL configuration utility
MYSQL_CONFIG ?= mysql_config

# Compile the expense tracker
tracker: main.c input.c tracker.h
	$(CC) $(CFLAGS) $(shell $(MYSQL_CONFIG) --cflags) main.c input.c -o $@ $(shell $(MYSQL_CONFIG) --libs)

# Compile and execute validation tests
test: test.c input.c tracker.h
	$(CC) $(CFLAGS) test.c input.c -o test
	./test

# Remove compiled executables
clean:
	rm -f tracker test

.PHONY: test clean
