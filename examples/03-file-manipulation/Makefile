# File Manipulation Example Makefile
# Demonstrates binary file I/O and analysis

CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2 -g
TARGET = file_ops
SOURCE = file_ops.c
BINARY_FILE = sample_data.clry
EXTRACT_FILES = extracted_record_*.dat

# Build the file manipulation program
all: $(TARGET)
	@echo "File manipulation example built successfully!"
	@echo "Run 'make run' to execute the program"
	@echo "Run 'make analyze' to analyze created files"
	@echo "Run 'make imhex' to open binary files in ImHex"

$(TARGET): $(SOURCE)
	@echo "Compiling file manipulation program..."
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

# Run the program and demonstrate file operations
run: $(TARGET)
	@echo "Running file manipulation demo..."
	@echo "=================================="
	./$(TARGET)
	@echo ""
	@echo "Checking created files:"
	@ls -la $(BINARY_FILE) $(EXTRACT_FILES) 2>/dev/null || echo "Extract files will be created during execution"
	@echo ""
	@echo "Binary file structure analysis:"
	@file $(BINARY_FILE) 2>/dev/null || echo "Binary file will be analyzed after creation"

# Analyze binary files with system tools
analyze: $(TARGET) run
	@echo "File Analysis with System Tools"
	@echo "==============================="
	@echo ""
	@echo "1. File type detection:"
	@file $(BINARY_FILE)
	@echo ""
	@echo "2. Hex dump (first 256 bytes):"
	@hexdump -C $(BINARY_FILE) | head -20
	@echo ""
	@echo "3. Strings extraction:"
	@strings $(BINARY_FILE)
	@echo ""
	@echo "4. File size and structure:"
	@ls -la $(BINARY_FILE)
	@echo ""
	@echo "5. Extract files analysis:"
	@ls -la $(EXTRACT_FILES) 2>/dev/null || echo "No extract files found"

# Open binary file in ImHex for visual analysis
imhex: $(TARGET) run
	@echo "Opening binary files in ImHex..."
	@echo "================================"
	@if command -v imhex >/dev/null 2>&1; then \
		echo "Starting ImHex with sample_data.clry..."; \
		imhex $(BINARY_FILE) & \
		sleep 2; \
		echo ""; \
		echo "ImHex Analysis Guide:"; \
		echo "1. File is opened with custom .clry format"; \
		echo "2. Header starts at offset 0x00 (56 bytes)"; \
		echo "3. Records follow immediately after header"; \
		echo "4. Each record has: ID(4) + Type(1) + Length(2) + Flags(4) + Data(variable)"; \
		echo "5. Look for magic 'CLRY' at start"; \
		echo "6. Timestamp is Unix epoch at offset 0x10"; \
		echo ""; \
		echo "Pattern suggestions for ImHex:"; \
		echo "- Create struct for FileHeader (56 bytes)"; \
		echo "- Create struct for DataRecord (variable)"; \
		echo "- Use data inspector for numeric values"; \
	else \
		echo "ImHex not found. Install with: sudo dnf install imhex"; \
		echo "Alternative: Use 'make hexdump' for basic analysis"; \
	fi

# Alternative hex analysis without ImHex
hexdump: $(TARGET) run
	@echo "Hex Analysis without ImHex"
	@echo "=========================="
	@echo ""
	@echo "Full hex dump of binary file:"
	@hexdump -C $(BINARY_FILE)
	@echo ""
	@echo "Header analysis (first 56 bytes):"
	@hexdump -C $(BINARY_FILE) | head -4
	@echo ""
	@echo "ASCII strings in file:"
	@strings -a $(BINARY_FILE)

# Test different scenarios
test: $(TARGET)
	@echo "Testing file manipulation scenarios..."
	@echo "====================================="
	@./$(TARGET)
	@echo ""
	@echo "Testing file integrity:"
	@if [ -f $(BINARY_FILE) ]; then \
		echo "✓ Binary file created successfully"; \
		echo "✓ File size: $$(stat -c%s $(BINARY_FILE)) bytes"; \
		echo "✓ Magic number check:"; \
		if head -c 4 $(BINARY_FILE) | grep -q "CLRY"; then \
			echo "  ✓ Magic 'CLRY' found"; \
		else \
			echo "  ✗ Magic number verification failed"; \
		fi; \
	else \
		echo "✗ Binary file creation failed"; \
	fi

# Clean up generated files
clean:
	@echo "Cleaning file manipulation example..."
	rm -f $(TARGET)
	rm -f $(BINARY_FILE)
	rm -f $(EXTRACT_FILES)
	@echo "Cleanup completed"

# Development help
help:
	@echo "File Manipulation Example - Available Targets:"
	@echo "=============================================="
	@echo "  all      - Build the file manipulation program"
	@echo "  run      - Execute the program and create binary files"
	@echo "  analyze  - Analyze created files with system tools"
	@echo "  imhex    - Open binary file in ImHex hex editor"
	@echo "  hexdump  - Basic hex analysis without ImHex"
	@echo "  test     - Test file creation and integrity"
	@echo "  clean    - Remove all generated files"
	@echo "  help     - Show this help message"
	@echo ""
	@echo "Learning Path:"
	@echo "1. make run    - Create and analyze binary files"
	@echo "2. make analyze - Deep dive with system tools"
	@echo "3. make imhex  - Visual binary analysis"
	@echo "4. Study file_ops.c to understand the format"
	@echo ""
	@echo "Binary Format Details:"
	@echo "- Custom .clry format with structured headers"
	@echo "- Multiple record types (text, binary, numeric)"
	@echo "- Checksum validation and integrity checking"
	@echo "- Perfect for learning binary file manipulation"

.PHONY: all run analyze imhex hexdump test clean help