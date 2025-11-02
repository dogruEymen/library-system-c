CC := gcc
CFLAGS := -Wall -Wextra -O2
TARGET := bin/library
SRC := src/main.c

.PHONY: all build run clean fmt

all: build

build:
	mkdir -p bin
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: build
	./$(TARGET)

clean:
	rm -rf bin

fmt:
	# optional: apply formatting if you use clang-format
	@command -v clang-format >/dev/null 2>&1 && clang-format -i $(SRC) || echo "clang-format not found; skipping"
