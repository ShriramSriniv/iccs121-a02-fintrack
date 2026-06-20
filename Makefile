# Makefile for the Personal Finance Tracker
#
# Targets:
#   make          Run clean, build the executable, then create the dist ZIP
#   make build    Compile the sources into release/fintrack
#   make clean    Remove object files and the executable
#   make dist     Build, then package the project into dist/fintrack.zip
#
# Object files are kept in build/ so the src/ folder stays clean and the
# distribution ZIP never picks up stray .o files.

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -Iinclude

SRC_DIR    = src
INC_DIR    = include
BUILD_DIR  = build
REL_DIR    = release
DIST_DIR   = dist
LOG_DIR    = logs
REPORT_DIR = report

# Collect every source file and map it to a matching object file in build/.
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))

TARGET = $(REL_DIR)/fintrack

.PHONY: all build clean dist

# Default target: clean first, then compile, then package.
all:
	$(MAKE) clean
	$(MAKE) build
	$(MAKE) dist

# Build the executable.
build: $(TARGET)

$(TARGET): $(OBJECTS)
	@mkdir -p $(REL_DIR)
	$(CC) $(CFLAGS) -o $@ $(OBJECTS)
	@echo "Built $(TARGET)"

# Compile a single source file into an object file.
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Remove build artifacts and the executable.
clean:
	rm -rf $(BUILD_DIR)
	rm -f $(TARGET)
	@echo "Cleaned build artifacts"

# Package the source, headers, log, report, and Makefile into a ZIP.
dist: build
	@mkdir -p $(DIST_DIR)
	rm -f $(DIST_DIR)/fintrack.zip
	zip -r $(DIST_DIR)/fintrack.zip \
		$(SRC_DIR) \
		$(INC_DIR) \
		$(LOG_DIR)/transaction_log.txt \
		$(REPORT_DIR) \
		Makefile
	@echo "Created $(DIST_DIR)/fintrack.zip"
