CC=gcc
CFLAGS=-Wall -g

.PHONY: clean

build/main: build/main.o
	$(CC) $^ -o $@

build/main.o: main.c build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir build

clean:
	rm build/*