# Makefile for C Binary Analysis Demonstration
# This demonstrates building and analyzing a simple C program

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra
TARGET = hello
SOURCE = hello.c

# Default target
.PHONY: all clean run analyze imhex help info sections disasm symbols strings

all: $(TARGET)

# Build the program
$(TARGET): $(SOURCE)
	@echo "Building $(TARGET)..."
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)
	@echo "Build complete!"
	@echo "Binary size: $$(stat -f%z $(TARGET) 2>/dev/null || stat -c%s $(TARGET)) bytes"

# Run the program
run: $(TARGET)
	@echo "Running $(TARGET)..."
	./$(TARGET)

# Basic file information
info: $(TARGET)
	@echo "=== File Information ==="
	file $(TARGET)
	@echo
	@echo "=== Size Information ==="
	ls -lh $(TARGET)
	@echo
	@echo "=== Checksums ==="
	md5sum $(TARGET)
	sha256sum $(TARGET)

# Analyze the binary with various tools
analyze: $(TARGET) info sections symbols strings disasm
	@echo
	@echo "=== Analysis Complete ==="
	@echo "Use 'make imhex' to open in ImHex for visual analysis"

# Show ELF sections
sections: $(TARGET)
	@echo
	@echo "=== ELF Header ==="
	readelf -h $(TARGET)
	@echo
	@echo "=== Section Headers ==="
	readelf -S $(TARGET)
	@echo
	@echo "=== Program Headers ==="
	readelf -l $(TARGET)

# Show symbols
symbols: $(TARGET)
	@echo
	@echo "=== Symbol Table ==="
	nm $(TARGET) 2>/dev/null || echo "Binary is stripped"
	@echo
	@echo "=== Dynamic Symbols ==="
	nm -D $(TARGET) 2>/dev/null || echo "No dynamic symbols"
	@echo
	@echo "=== Dynamic Dependencies ==="
	ldd $(TARGET)

# Extract strings
strings: $(TARGET)
	@echo
	@echo "=== Strings in Binary ==="
	strings $(TARGET)

# Disassemble main function
disasm: $(TARGET)
	@echo
	@echo "=== Disassembly of main() (Intel Syntax) ==="
	objdump -d -M intel $(TARGET) | sed -n '/<main>/,/^$$/p' | head -n 20

# Full disassembly in Intel syntax
disasm-full: $(TARGET)
	@echo
	@echo "=== Full Disassembly (Intel Syntax) ==="
	objdump -d -M intel $(TARGET)

# Open in ImHex
imhex: $(TARGET)
	@echo "Opening $(TARGET) in ImHex..."
	@if command -v imhex >/dev/null 2>&1; then \
		imhex $(TARGET) & \
	else \
		echo "Error: ImHex not found. Install it with:"; \
		echo "  sudo dnf install imhex"; \
	fi

# Create optimized versions for comparison
optimize: $(SOURCE)
	@echo "Creating optimized versions..."
	$(CC) -O0 $(SOURCE) -o $(TARGET)_O0
	$(CC) -O1 $(SOURCE) -o $(TARGET)_O1
	$(CC) -O2 $(SOURCE) -o $(TARGET)_O2
	$(CC) -O3 $(SOURCE) -o $(TARGET)_O3
	@echo "Optimization comparison:"
	@ls -lh $(TARGET)_O*

# Create debug version
debug: $(SOURCE)
	@echo "Creating debug version..."
	$(CC) $(CFLAGS) -g -O0 $(SOURCE) -o $(TARGET)_debug
	@echo "Debug version created: $(TARGET)_debug"

# Create static version
static: $(SOURCE)
	@echo "Creating static version..."
	$(CC) $(CFLAGS) -static $(SOURCE) -o $(TARGET)_static
	@echo "Static version created: $(TARGET)_static"
	@echo "Size comparison:"
	@ls -lh $(TARGET) $(TARGET)_static

# Compare different builds
compare: optimize debug static
	@echo "=== Size Comparison ==="
	@ls -lh $(TARGET)* | sort -k5 -h
	@echo
	@echo "=== String Count Comparison ==="
	@for f in $(TARGET)*; do \
		echo "$$f: $$(strings $$f | wc -l) strings"; \
	done

# Hex dump first 256 bytes
hexdump: $(TARGET)
	@echo "=== First 256 bytes in hex ==="
	hexdump -C $(TARGET) | head -n 16

# Security analysis
security: $(TARGET)
	@echo "=== Security Features ==="
	@echo "Checking for security mitigations..."
	@if command -v checksec >/dev/null 2>&1; then \
		checksec --file=$(TARGET); \
	else \
		echo "checksec not available. Checking manually:"; \
		readelf -d $(TARGET) | grep -E "(RUNPATH|RPATH|BIND_NOW|PIE)"; \
		readelf -W -S $(TARGET) | grep -E "(\.plt\.got|\.got\.plt)"; \
	fi

# Performance timing
benchmark: $(TARGET)
	@echo "=== Performance Benchmark ==="
	@echo "Running 1000 iterations..."
	@time for i in $$(seq 1 1000); do ./$(TARGET) >/dev/null; done

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	rm -f $(TARGET) $(TARGET)_* *.o
	@echo "Clean complete!"

# View ImHex features guide
imhex-guide:
	@echo "Opening ImHex Features Guide..."
	@if command -v code >/dev/null 2>&1; then \
		code ImHex_Features_Guide.md; \
	elif command -v gedit >/dev/null 2>&1; then \
		gedit ImHex_Features_Guide.md & \
	else \
		less ImHex_Features_Guide.md; \
	fi

# Show help
help:
	@echo "Available targets:"
	@echo "  all       - Build the program (default)"
	@echo "  run       - Build and run the program"
	@echo "  analyze   - Complete analysis with multiple tools"
	@echo "  imhex     - Open binary in ImHex hex editor"
	@echo "  imhex-guide - View comprehensive ImHex features guide"
	@echo "  info      - Show basic file information"
	@echo "  sections  - Show ELF structure information"
	@echo "  symbols   - Show symbol tables and dependencies"
	@echo "  strings   - Extract strings from binary"
	@echo "  disasm    - Disassemble main function (Intel syntax)"
	@echo "  disasm-full - Full program disassembly (Intel syntax)"
	@echo "  optimize  - Create optimized versions (-O0 to -O3)"
	@echo "  debug     - Create debug version with symbols"
	@echo "  static    - Create statically linked version"
	@echo "  compare   - Compare different build variants"
	@echo "  hexdump   - Show hex dump of first 256 bytes"
	@echo "  security  - Check security mitigations"
	@echo "  benchmark - Simple performance test"
	@echo "  clean     - Remove all build artifacts"
	@echo "  help      - Show this help message"
	@echo
	@echo "Example workflow:"
	@echo "  make all analyze imhex"