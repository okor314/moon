CC = gcc
CFLAGS = -Wall -Wextra -std=c11 $(shell pkg-config --cflags sdl2)
LDFLAGS = $(shell pkg-config --libs sdl2) -lm

OBJECTS =  main.o point.o vector.o matrix.o objects.o 

main: $(OBJECTS)
	$(CC) $^ $(LDFLAGS) -o $@

$(OBJECTS): %.o: %.c
	$(CC) $(CFLAGS) -c $^ -o $@

