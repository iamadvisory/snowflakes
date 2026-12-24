COMPILER ?= clang

ifeq ($(COMPILER),gcc)
	CC := gcc
else ifeq ($(COMPILER),clang)
	CC := clang
else
	$(error Unsupported COMPILER=$(COMPILER) (use gcc or clang))
endif

CFLAGS  ?= -std=c17 -O2 -Wall -Wextra -D_POSIX_C_SOURCE=200809L
PREFIX  ?= /usr/local
BINDIR  ?= $(PREFIX)/bin

TARGET   = snowflakes
SRC      = snowflakes.c

.PHONY: all install uninstall clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $<

install: $(TARGET)
	install -d "$(DESTDIR)$(BINDIR)"
	install -m 0755 "$(TARGET)" "$(DESTDIR)$(BINDIR)/$(TARGET)"

uninstall:
	rm -f "$(DESTDIR)$(BINDIR)/$(TARGET)"

clean:
	rm -f $(TARGET)
