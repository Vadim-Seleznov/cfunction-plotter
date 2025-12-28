CC = gcc
CFLAGS = $(shell sdl2-config --cflags) -Wall -Wextra -g
LIBS = $(shell sdl2-config --libs) -lm

SRC = plot.c tinyexpr.c
OUT = plot

all:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT) $(LIBS)

clean:
	rm -f $(OUT)

