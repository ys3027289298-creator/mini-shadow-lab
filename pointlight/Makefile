CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: pointlight

pointlight: src/pointlight.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: pointlight
	./pointlight

clean:
	rm -f pointlight
