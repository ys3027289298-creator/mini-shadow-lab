CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: vssm

vssm: src/vssm.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: vssm
	./vssm

clean:
	rm -f vssm
