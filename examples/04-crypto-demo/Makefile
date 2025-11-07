# Cryptography Demo Makefile
# Demonstrates encryption, hashing, and security analysis

CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2 -g
LDFLAGS = -lm
TARGET = crypto
SOURCE = crypto.c
CRYPTO_FILE = crypto_analysis.dat

# Build the cryptography demo program
all: $(TARGET)
	@echo "Cryptography demo built successfully!"
	@echo "Run 'make run' to execute the program"
	@echo "Run 'make analyze' to perform security analysis"
	@echo "Run 'make imhex' to open crypto files in ImHex"

$(TARGET): $(SOURCE)
	@echo "Compiling cryptography demo program..."
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE) $(LDFLAGS)

# Run the program and demonstrate crypto operations
run: $(TARGET)
	@echo "Running cryptography demo..."
	@echo "============================"
	./$(TARGET)
	@echo ""
	@echo "Checking created crypto files:"
	@ls -la $(CRYPTO_FILE) 2>/dev/null || echo "Crypto file will be created during execution"
	@echo ""
	@echo "Basic crypto file analysis:"
	@file $(CRYPTO_FILE) 2>/dev/null || echo "Crypto file will be analyzed after creation"

# Comprehensive security analysis
analyze: $(TARGET) run
	@echo "Cryptographic Security Analysis"
	@echo "==============================="
	@echo ""
	@echo "1. File structure analysis:"
	@file $(CRYPTO_FILE)
	@echo ""
	@echo "2. Entropy analysis with ent (if available):"
	@if command -v ent >/dev/null 2>&1; then \
		ent $(CRYPTO_FILE); \
	else \
		echo "   ent tool not found - install with: sudo dnf install ent"; \
		echo "   Using basic analysis instead:"; \
		wc -c $(CRYPTO_FILE); \
	fi
	@echo ""
	@echo "3. String analysis (plaintext leakage):"
	@strings $(CRYPTO_FILE) | head -20
	@echo ""
	@echo "4. Hex pattern analysis (first 256 bytes):"
	@hexdump -C $(CRYPTO_FILE) | head -20
	@echo ""
	@echo "5. Binary diff analysis (if multiple files exist):"
	@if [ -f "$(CRYPTO_FILE).backup" ]; then \
		echo "   Comparing with backup:"; \
		diff <(hexdump -C $(CRYPTO_FILE)) <(hexdump -C $(CRYPTO_FILE).backup) | head -10; \
	else \
		echo "   No backup file for comparison"; \
	fi
	@echo ""
	@echo "6. Frequency analysis:"
	@od -t x1 $(CRYPTO_FILE) | cut -d' ' -f2- | tr ' ' '\n' | sort | uniq -c | sort -nr | head -10

# Open crypto files in ImHex for visual analysis
imhex: $(TARGET) run
	@echo "Opening crypto files in ImHex..."
	@echo "================================"
	@if command -v imhex >/dev/null 2>&1; then \
		echo "Starting ImHex with crypto analysis file..."; \
		imhex $(CRYPTO_FILE) & \
		sleep 2; \
		echo ""; \
		echo "ImHex Crypto Analysis Guide:"; \
		echo "1. Look for section markers (METHOD:XOR, METHOD:CAESAR, etc.)"; \
		echo "2. Compare entropy between plaintext and encrypted sections"; \
		echo "3. Use pattern search to find repeated encryption signatures"; \
		echo "4. Analyze byte frequency distributions"; \
		echo "5. Look for null bytes and padding patterns"; \
		echo ""; \
		echo "Crypto Analysis Techniques in ImHex:"; \
		echo "- Use Entropy view to identify random vs structured data"; \
		echo "- Search for magic bytes and method identifiers"; \
		echo "- Create bookmarks for different encryption sections"; \
		echo "- Use data inspector for hash values and keys"; \
		echo "- Compare different cipher outputs visually"; \
	else \
		echo "ImHex not found. Install with: sudo dnf install imhex"; \
		echo "Alternative: Use 'make hexdump' for basic analysis"; \
	fi

# Alternative crypto analysis without ImHex
hexdump: $(TARGET) run
	@echo "Hex Analysis for Cryptography"
	@echo "============================="
	@echo ""
	@echo "Full crypto file hex dump:"
	@hexdump -C $(CRYPTO_FILE)
	@echo ""
	@echo "Method signatures search:"
	@grep -ao "METHOD:[A-Z_]*" $(CRYPTO_FILE) 2>/dev/null || echo "No method signatures found in grep"
	@echo ""
	@echo "Encrypted vs plaintext sections:"
	@echo "Look for patterns like:"
	@echo "- Regular text: readable ASCII"
	@echo "- XOR cipher: may show patterns if key is short"
	@echo "- Caesar cipher: shifted but still structured"
	@echo "- Random data: high entropy, no visible patterns"

# Security testing and vulnerability analysis
security: $(TARGET) run
	@echo "Security Vulnerability Analysis"
	@echo "==============================="
	@echo ""
	@echo "1. Checking for hardcoded keys in binary:"
	@strings $(TARGET) | grep -i -E "(key|password|secret|crypto)" || echo "   No obvious key strings found"
	@echo ""
	@echo "2. Analyzing crypto file for vulnerabilities:"
	@echo "   a) Plaintext leakage in crypto file:"
	@strings $(CRYPTO_FILE) | wc -l
	@echo "      strings found (fewer is better for encrypted data)"
	@echo ""
	@echo "   b) Repeated patterns (may indicate weak encryption):"
	@hexdump -C $(CRYPTO_FILE) | cut -c11-58 | sort | uniq -c | sort -nr | head -5
	@echo ""
	@echo "   c) Null bytes (may indicate padding issues):"
	@hexdump -C $(CRYPTO_FILE) | grep -c "00 00 00 00" || echo "      No obvious null patterns"
	@echo ""
	@echo "3. Timing analysis setup:"
	@echo "   Run multiple times and compare execution times:"
	@time ./$(TARGET) >/dev/null 2>&1
	@echo ""
	@echo "4. Memory analysis (if valgrind available):"
	@if command -v valgrind >/dev/null 2>&1; then \
		echo "   Running memory leak detection..."; \
		valgrind --tool=memcheck --leak-check=yes --show-reachable=yes --num-callers=20 --track-fds=yes ./$(TARGET) 2>&1 | grep -E "(definitely lost|possibly lost|ERROR SUMMARY)" || echo "   Valgrind analysis complete"; \
	else \
		echo "   Valgrind not available for memory analysis"; \
	fi

# Cryptanalysis challenges
challenges: $(TARGET) run
	@echo "Cryptanalysis Challenges"
	@echo "======================="
	@echo ""
	@echo "Challenge 1: Frequency Analysis"
	@echo "Find the Caesar cipher shift value by analyzing letter frequencies"
	@echo ""
	@echo "Challenge 2: XOR Key Recovery"
	@echo "If you know part of the plaintext, can you recover the XOR key?"
	@echo ""
	@echo "Challenge 3: Pattern Recognition" 
	@echo "Identify which sections use which encryption methods"
	@echo ""
	@echo "Challenge 4: Entropy Analysis"
	@echo "Compare the entropy of different sections - which is most random?"
	@echo ""
	@echo "Tools for challenges:"
	@echo "1. Use frequency analysis on Caesar cipher sections"
	@echo "2. XOR known plaintext with ciphertext to find key"
	@echo "3. Look for method signatures in hex view"
	@echo "4. Calculate and compare entropy values"

# Benchmark crypto operations
benchmark: $(TARGET)
	@echo "Cryptographic Performance Benchmarking"
	@echo "======================================"
	@echo ""
	@echo "Testing encryption speed (10000 iterations):"
	@time -p bash -c 'for i in {1..10000}; do ./$(TARGET) >/dev/null; done' 2>&1 | grep real
	@echo ""
	@echo "Memory usage during crypto operations:"
	@/usr/bin/time -v ./$(TARGET) 2>&1 | grep -E "(Maximum resident|User time|System time)" || echo "Detailed timing not available"

# Generate different crypto files for comparison
variants: $(TARGET)
	@echo "Generating crypto variants for comparison..."
	@./$(TARGET) && mv $(CRYPTO_FILE) $(CRYPTO_FILE).variant1
	@./$(TARGET) && mv $(CRYPTO_FILE) $(CRYPTO_FILE).variant2  
	@./$(TARGET) && mv $(CRYPTO_FILE) $(CRYPTO_FILE).variant3
	@echo "Created multiple variants for analysis"
	@echo "Compare with: diff -u <(hexdump -C file1) <(hexdump -C file2)"

# Clean up generated files
clean:
	@echo "Cleaning cryptography demo..."
	rm -f $(TARGET)
	rm -f $(CRYPTO_FILE)
	rm -f $(CRYPTO_FILE).*
	@echo "Cleanup completed"

# Development help
help:
	@echo "Cryptography Demo - Available Targets:"
	@echo "====================================="
	@echo "  all        - Build the cryptography demonstration program"
	@echo "  run        - Execute crypto operations and create analysis files"
	@echo "  analyze    - Comprehensive security analysis of crypto data"
	@echo "  imhex      - Open crypto files in ImHex hex editor"
	@echo "  hexdump    - Basic hex analysis without ImHex"
	@echo "  security   - Security vulnerability analysis"
	@echo "  challenges - Cryptanalysis challenges and exercises"
	@echo "  benchmark  - Performance benchmarking of crypto operations"
	@echo "  variants   - Generate multiple crypto files for comparison"
	@echo "  clean      - Remove all generated files"
	@echo "  help       - Show this help message"
	@echo ""
	@echo "Learning Path:"
	@echo "1. make run      - Create and analyze crypto files"
	@echo "2. make security - Identify security vulnerabilities"
	@echo "3. make imhex    - Visual binary analysis"
	@echo "4. make challenges - Practice cryptanalysis skills"
	@echo ""
	@echo "Crypto Analysis Focus Areas:"
	@echo "- Encryption algorithm comparison (XOR, Caesar, ROT13)"
	@echo "- Hash function behavior and collision resistance"
	@echo "- Key generation and entropy analysis"
	@echo "- Security vulnerability identification"
	@echo "- Binary pattern recognition in encrypted data"

.PHONY: all run analyze imhex hexdump security challenges benchmark variants clean help