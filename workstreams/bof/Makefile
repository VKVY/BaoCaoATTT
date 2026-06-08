CC ?= gcc
CFLAGS ?= -O0 -g
ASAN_FLAGS ?= -fsanitize=address -fno-omit-frame-pointer

.PHONY: all clean

all: bof_vulnerable bof_patched bof_vulnerable_asan bof_patched_asan

bof_vulnerable: src/bof_vulnerable.c
	$(CC) $(CFLAGS) -Wall -Wextra -o $@ $<

bof_patched: src/bof_patched.c
	$(CC) $(CFLAGS) -Wall -Wextra -o $@ $<

bof_vulnerable_asan: src/bof_vulnerable.c
	$(CC) $(CFLAGS) $(ASAN_FLAGS) -Wall -Wextra -o $@ $<

bof_patched_asan: src/bof_patched.c
	$(CC) $(CFLAGS) $(ASAN_FLAGS) -Wall -Wextra -o $@ $<

clean:
	rm -f bof_vulnerable bof_patched bof_vulnerable_asan bof_patched_asan
