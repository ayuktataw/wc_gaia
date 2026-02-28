CC = gcc
CFLAGS = -std=c11 -Wall -Wextra
LDFLAGS = 

# Directories
SRC_DIR = src
TEST_DIR = tests
BIN_DIR = .

# Main executable
TARGET = $(BIN_DIR)/wc_gaia
MAIN_SRC = $(SRC_DIR)/program.c $(SRC_DIR)/hillman_wc.c
MAIN_OBJS = $(SRC_DIR)/program.o $(SRC_DIR)/hillman_wc.o

# Test executable
TEST_TARGET = $(TEST_DIR)/test_wc
TEST_SRC = $(TEST_DIR)/test_wc.c $(SRC_DIR)/hillman_wc.c
TEST_OBJS = $(TEST_DIR)/test_wc.o $(SRC_DIR)/hillman_wc.o

# Default target
all: $(TARGET)

# Build main program
$(TARGET): $(MAIN_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Build object files in src/
$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -I$(SRC_DIR) -c $< -o $@

# Build object files in tests/
$(TEST_DIR)/%.o: $(TEST_DIR)/%.c
	$(CC) $(CFLAGS) -I$(SRC_DIR) -D_POSIX_C_SOURCE=200809L -c $< -o $@

# Build and run tests
test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(TEST_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Clean build artifacts
clean:
	rm -f $(TARGET) $(MAIN_OBJS) $(TEST_TARGET) $(TEST_OBJS)

# Install binary and man page
install:
	install -d "$(DESTDIR)$(PREFIX)/bin"
	install -m 755 $(TARGET) "$(DESTDIR)$(PREFIX)/bin/$(notdir $(TARGET))"
	install -d "$(DESTDIR)$(PREFIX)/share/man/man1"
	install -m 644 doc/wc_gaia.1 "$(DESTDIR)$(PREFIX)/share/man/man1/wc_gaia.1"

uninstall:
	rm -f "$(DESTDIR)$(PREFIX)/bin/$(notdir $(TARGET))"
	rm -f "$(DESTDIR)$(PREFIX)/share/man/man1/wc_gaia.1"

# default install prefix
PREFIX ?= /usr/local
DESTDIR ?=

# Phony targets
.PHONY: all test clean
