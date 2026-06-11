# ─────────────────────────────────────────────────────────────────────────────
# Makefile — Snake Game in C
# JoshTech Technologies
#
# Targets:
#   make          → build release binary  (./snake)
#   make debug    → build with debug symbols
#   make clean    → remove build artefacts
#   make run      → build and launch immediately
#   make install  → install to /usr/local/bin  (Linux/macOS)
#   make uninstall→ remove from /usr/local/bin
# ─────────────────────────────────────────────────────────────────────────────

# ── Compiler & Flags ─────────────────────────────────────────────────────────
CC      := gcc
TARGET  := snake

CFLAGS  := -Wall -Wextra -Wpedantic -std=c99 -I include
LDFLAGS :=

# Release: optimise for speed
RELEASE_FLAGS := -O2

# Debug: symbols + address sanitiser
DEBUG_FLAGS   := -g3 -O0 -fsanitize=address,undefined

# ── Sources ───────────────────────────────────────────────────────────────────
SRC_DIR := src
SRC     := $(wildcard $(SRC_DIR)/*.c)

# ── Build Directories ─────────────────────────────────────────────────────────
BUILD_DIR       := build
DEBUG_BUILD_DIR := build_debug

OBJ          := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o,       $(SRC))
DEBUG_OBJ    := $(patsubst $(SRC_DIR)/%.c, $(DEBUG_BUILD_DIR)/%.o, $(SRC))

# ── Default Target: Release Build ────────────────────────────────────────────
.PHONY: all
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(RELEASE_FLAGS) $(LDFLAGS) -o $@ $^
	@echo "✓  Built $(TARGET) (release)"

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(RELEASE_FLAGS) -c -o $@ $<

$(BUILD_DIR):
	mkdir -p $@

# ── Debug Build ───────────────────────────────────────────────────────────────
.PHONY: debug
debug: $(TARGET)_debug

$(TARGET)_debug: $(DEBUG_OBJ)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) $(LDFLAGS) -o $@ $^
	@echo "✓  Built $(TARGET)_debug (debug + ASan)"

$(DEBUG_BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(DEBUG_BUILD_DIR)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) -c -o $@ $<

$(DEBUG_BUILD_DIR):
	mkdir -p $@

# ── Run ───────────────────────────────────────────────────────────────────────
.PHONY: run
run: $(TARGET)
	./$(TARGET)

# ── Install / Uninstall ───────────────────────────────────────────────────────
INSTALL_DIR := /usr/local/bin

.PHONY: install
install: $(TARGET)
	install -m 755 $(TARGET) $(INSTALL_DIR)/$(TARGET)
	@echo "✓  Installed to $(INSTALL_DIR)/$(TARGET)"

.PHONY: uninstall
uninstall:
	rm -f $(INSTALL_DIR)/$(TARGET)
	@echo "✓  Uninstalled $(INSTALL_DIR)/$(TARGET)"

# ── Clean ─────────────────────────────────────────────────────────────────────
.PHONY: clean
clean:
	rm -rf $(BUILD_DIR) $(DEBUG_BUILD_DIR) $(TARGET) $(TARGET)_debug
	@echo "✓  Cleaned build artefacts"

# ── Help ──────────────────────────────────────────────────────────────────────
.PHONY: help
help:
	@echo ""
	@echo "  Snake Game — Build Targets"
	@echo "  ─────────────────────────────────────────────"
	@echo "  make           Build release binary (./snake)"
	@echo "  make debug     Build with debug symbols + ASan"
	@echo "  make run       Build and launch immediately"
	@echo "  make install   Install to $(INSTALL_DIR)"
	@echo "  make uninstall Remove from $(INSTALL_DIR)"
	@echo "  make clean     Remove all build artefacts"
	@echo ""
