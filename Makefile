CC ?= gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic

.PHONY: all test clean

all: benchmark

benchmark: benchmark.o sort.o generate.o
	$(CC) $(CFLAGS) -o $@ $^

benchmark.o: benchmark.c sort.h generate.h
	$(CC) $(CFLAGS) -c $< -o $@

sort.o: sort.c sort.h
	$(CC) $(CFLAGS) -c $< -o $@

generate.o: generate.c generate.h
	$(CC) $(CFLAGS) -c $< -o $@

tests/test_sort: tests/test_sort.c sort.c sort.h
	$(CC) $(CFLAGS) -o $@ tests/test_sort.c sort.c

test: tests/test_sort
	./tests/test_sort

clean:
	rm -f benchmark benchmark.exe *.o tests/test_sort tests/test_sort.exe
