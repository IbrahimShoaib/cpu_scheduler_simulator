# CPU Scheduler Simulator Makefile
# Compiler and flags
CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Werror
CXXFLAGS += -Wconversion -Wshadow -Wnon-virtual-dtor -Wold-style-cast
CXXFLAGS += -Wcast-align -Wunused -Woverloaded-virtual

# Debug/Release configurations
DEBUG_FLAGS := -g -O0 -DDEBUG
RELEASE_FLAGS := -O2 -DNDEBUG

# Default to debug build
BUILD_TYPE ?= debug

ifeq ($(BUILD_TYPE),release)
    CXXFLAGS += $(RELEASE_FLAGS)
else
    CXXFLAGS += $(DEBUG_FLAGS)
endif

# Project structure
SRC_DIR := .
BUILD_DIR := build
TARGET := scheduler_sim

# Source and object files
SRCS := main.cpp scheduler.cpp
OBJS := $(SRCS:%.cpp=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

# Header files (for dependency tracking)
HEADERS := process.h scheduler.h fifo_scheduler.h sjf_scheduler.h \
           priority_scheduler.h rr_scheduler.h utils.h

# Default target
.PHONY: all
all: $(TARGET)

# Create build directory
$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

# Link the executable
$(TARGET): $(OBJS)
	@echo "Linking $@..."
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "Build complete: $@"

# Compile source files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp $(HEADERS) | $(BUILD_DIR)
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

# Include dependency files
-include $(DEPS)

# Run the simulator
.PHONY: run
run: $(TARGET)
	./$(TARGET)

# Run with custom input file
.PHONY: run-file
run-file: $(TARGET)
	@if [ -z "$(FILE)" ]; then \
		echo "Usage: make run-file FILE=<filename>"; \
	else \
		./$(TARGET) $(FILE); \
	fi

# Release build
.PHONY: release
release:
	$(MAKE) BUILD_TYPE=release

# Debug build
.PHONY: debug
debug:
	$(MAKE) BUILD_TYPE=debug

# Clean build artifacts
.PHONY: clean
clean:
	@echo "Cleaning build artifacts..."
	rm -rf $(BUILD_DIR) $(TARGET)
	@echo "Clean complete."

# Deep clean (includes backup files)
.PHONY: distclean
distclean: clean
	rm -f *~ *.bak

# Rebuild everything
.PHONY: rebuild
rebuild: clean all

# Show help
.PHONY: help
help:
	@echo "CPU Scheduler Simulator - Build Targets"
	@echo "========================================"
	@echo ""
	@echo "  make              - Build debug version"
	@echo "  make release      - Build optimized release version"
	@echo "  make debug        - Build debug version"
	@echo "  make run          - Build and run with default input (pid.txt)"
	@echo "  make run-file FILE=<file> - Run with custom input file"
	@echo "  make clean        - Remove build artifacts"
	@echo "  make distclean    - Remove all generated files"
	@echo "  make rebuild      - Clean and rebuild"
	@echo "  make help         - Show this help message"
	@echo ""
	@echo "Examples:"
	@echo "  make run"
	@echo "  make run-file FILE=my_processes.txt"
	@echo "  make release && ./scheduler_sim"
