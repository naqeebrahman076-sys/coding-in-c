CC      ?= gcc
CFLAGS  ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Werror
LDFLAGS ?=
BUILD   ?= build

COMMON_HDR := src/util.h
COMMON_OBJ := $(BUILD)/util.o
PROGRAMS   := number_triangle inverse_number_triangle alphabet_triangle star_x \
              basic_2d snake_print spiral_print wave_print
BINARIES   := $(addprefix $(BUILD)/,$(PROGRAMS))

.PHONY: all test sanitize clean help

all: $(BINARIES)

$(BUILD):
	mkdir -p $@

$(COMMON_OBJ): src/util.c $(COMMON_HDR) | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%: src/%.c $(COMMON_HDR) $(COMMON_OBJ) | $(BUILD)
	$(CC) $(CFLAGS) $< $(COMMON_OBJ) $(LDFLAGS) -o $@

test: all
	BIN_DIR=$(abspath $(BUILD)) ./tests/run_tests.sh

# Rebuild everything with AddressSanitizer + UndefinedBehaviorSanitizer and run the suite.
sanitize: clean
	$(MAKE) all \
		CFLAGS="$(CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer -g" \
		LDFLAGS="-fsanitize=address,undefined"
	BIN_DIR=$(abspath $(BUILD)) ./tests/run_tests.sh

clean:
	rm -rf $(BUILD)

help:
	@echo "Targets: all (default), test, sanitize, clean, help"
	@echo "Programs: $(PROGRAMS)"
	@echo "Run a program with: ./build/<program>"
