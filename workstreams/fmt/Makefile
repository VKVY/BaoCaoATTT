CC ?= gcc
CFLAGS ?= -O0 -g
WARN_FLAGS ?= -Wall -Wextra -Wformat -Wformat-security

.PHONY: all clean

all: fmt_vulnerable fmt_patched

fmt_vulnerable: src/fmt_vulnerable.c
	$(CC) $(CFLAGS) $(WARN_FLAGS) -o $@ $<

fmt_patched: src/fmt_patched.c
	$(CC) $(CFLAGS) $(WARN_FLAGS) -o $@ $<

clean:
	rm -f fmt_vulnerable fmt_patched
