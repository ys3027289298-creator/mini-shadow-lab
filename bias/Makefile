CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: bias

bias: src/bias.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: bias
	./bias

clean:
	rm -f bias
