CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -O2
INCLUDES = -Iinclude
SRCDIR = src
OBJDIR = build/obj
BINDIR = build/bin
TESTDIR = tests/vulnerable_programs

# Source files
SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
MAIN_OBJ = $(OBJDIR)/main.o
LIB_OBJECTS = $(filter-out $(MAIN_OBJ), $(OBJECTS))

# Target executable
TARGET = $(BINDIR)/memory-safety-tool

# Test programs
TEST_SOURCES = $(wildcard $(TESTDIR)/*.c)
TEST_TARGETS = $(TEST_SOURCES:$(TESTDIR)/%.c=$(BINDIR)/%)

.PHONY: all clean test install

all: $(TARGET) $(TEST_TARGETS)

# Create directories
$(OBJDIR):
	mkdir -p $(OBJDIR)

$(BINDIR):
	mkdir -p $(BINDIR)

# Compile source files
$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Link main executable
$(TARGET): $(OBJECTS) | $(BINDIR)
	$(CC) $(OBJECTS) -o $@

# Compile test programs
$(BINDIR)/%: $(TESTDIR)/%.c | $(BINDIR)
	$(CC) $(CFLAGS) $< -o $@

# Run tests
test: $(TARGET) $(TEST_TARGETS)
	@echo "Running memory safety analysis on test programs..."
	@for test in $(TEST_TARGETS); do \
		echo "=== Testing $$test ==="; \
		$(TARGET) --static $$test.c || true; \
		echo; \
	done

# Clean build artifacts
clean:
	rm -rf build/

# Install (copy to system path)
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/ 2>/dev/null || echo "Note: Could not install to /usr/local/bin (permission denied)"

# Help
help:
	@echo "Available targets:"
	@echo "  all      - Build the memory safety tool and test programs"
	@echo "  test     - Run analysis on test programs"
	@echo "  clean    - Remove build artifacts"
	@echo "  install  - Install tool to system path"
	@echo "  help     - Show this help message"