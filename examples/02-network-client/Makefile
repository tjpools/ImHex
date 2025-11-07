# Makefile for Network Client Binary Analysis
# Demonstrates HTTP networking and traffic analysis with ImHex

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = client
SOURCE = client.c

# Network analysis tools
TCPDUMP_OPTS = -i any -w network_capture.pcap
WIRESHARK_FILTER = "tcp.port == 80"

# Default target
.PHONY: all clean run analyze imhex help info network-analysis proxy-demo

all: $(TARGET)

# Build the network client
$(TARGET): $(SOURCE)
	@echo "Building network client..."
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)
	@echo "Build complete!"
	@echo "Binary size: $$(stat -f%z $(TARGET) 2>/dev/null || stat -c%s $(TARGET)) bytes"

# Run the network client
run: $(TARGET)
	@echo "Running network client..."
	@echo "This will make an HTTP request to httpbin.org"
	@echo "Watch the network traffic and analyze the binary protocol!"
	@echo ""
	./$(TARGET)

# Run with custom parameters
run-custom: $(TARGET)
	@echo "Enter hostname (default: httpbin.org):"
	@read host; \
	echo "Enter path (default: /get):"; \
	read path; \
	echo "Enter port (default: 80):"; \
	read port; \
	./$(TARGET) $${host:-httpbin.org} $${path:-/get} $${port:-80}

# Basic file information
info: $(TARGET)
	@echo "=== Network Client Binary Information ==="
	file $(TARGET)
	@echo
	@echo "=== Size Analysis ==="
	ls -lh $(TARGET)
	@echo
	@echo "=== Network-Related Strings ==="
	strings $(TARGET) | grep -i -E "(http|tcp|socket|connect|host|get|post)"
	@echo
	@echo "=== Linked Libraries ==="
	ldd $(TARGET)

# Network-specific analysis
network-analysis: $(TARGET)
	@echo "=== Network Binary Analysis ==="
	@echo "Analyzing network-related symbols and functions..."
	@echo
	@echo "=== Network Function Symbols ==="
	nm $(TARGET) 2>/dev/null | grep -E "(socket|connect|send|recv|write|read|bind|listen)" || echo "Binary is stripped"
	@echo
	@echo "=== Dynamic Network Symbols ==="
	nm -D $(TARGET) 2>/dev/null | grep -E "(socket|connect|send|recv|write|read)" || echo "No dynamic symbols found"
	@echo
	@echo "=== System Call Analysis ==="
	@echo "Network-related system calls this binary may use:"
	@echo "  socket() - Create network socket"
	@echo "  connect() - Connect to remote host"
	@echo "  write()/send() - Send data"
	@echo "  read()/recv() - Receive data"
	@echo "  close() - Close socket"
	@echo
	@echo "=== Protocol Analysis ==="
	@echo "This client implements:"
	@echo "  - HTTP/1.1 protocol"
	@echo "  - TCP socket communication"
	@echo "  - DNS resolution via gethostbyname()"
	@echo "  - IPv4 networking (AF_INET)"

# Complete analysis including network aspects
analyze: $(TARGET) info network-analysis sections symbols strings disasm
	@echo
	@echo "=== Network Analysis Complete ==="
	@echo "Use 'make imhex' to examine binary structure"
	@echo "Use 'make proxy-demo' for live traffic capture"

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
	nm $(TARGET) 2>/dev/null | head -20 || echo "Binary is stripped"
	@echo
	@echo "=== Dynamic Symbols ==="
	nm -D $(TARGET) 2>/dev/null || echo "No dynamic symbols"
	@echo
	@echo "=== Dynamic Dependencies ==="
	ldd $(TARGET)

# Extract strings with network focus
strings: $(TARGET)
	@echo
	@echo "=== All Strings in Binary ==="
	strings $(TARGET)
	@echo
	@echo "=== Network-Related Strings ==="
	strings $(TARGET) | grep -i -E "(http|tcp|socket|host|get|post|user-agent|accept|connection)"

# Disassemble main and network functions
disasm: $(TARGET)
	@echo
	@echo "=== Disassembly of main() (Intel Syntax) ==="
	objdump -d -M intel $(TARGET) | sed -n '/<main>/,/^$$/p' | head -n 30
	@echo
	@echo "=== Network Function Disassembly ==="
	objdump -d -M intel $(TARGET) | grep -A 10 -B 2 "socket\|connect\|send\|recv" | head -n 50

# Full disassembly
disasm-full: $(TARGET)
	@echo
	@echo "=== Full Disassembly (Intel Syntax) ==="
	objdump -d -M intel $(TARGET)

# Open in ImHex
imhex: $(TARGET)
	@echo "Opening network client binary in ImHex..."
	@echo "Look for:"
	@echo "  - HTTP request strings"
	@echo "  - Network function calls"
	@echo "  - Socket structure definitions"
	@echo "  - String literals for headers"
	@if command -v imhex >/dev/null 2>&1; then \
		imhex $(TARGET) & \
	else \
		echo "Error: ImHex not found. Install with: sudo dnf install imhex"; \
	fi

# ImHex proxy demonstration
proxy-demo: $(TARGET)
	@echo "=== ImHex Network Proxy Demo ==="
	@echo "This will guide you through capturing live network traffic"
	@echo
	@echo "Step 1: Configure ImHex Proxy"
	@echo "  1. Open ImHex"
	@echo "  2. Go to Tools -> Network Proxy"
	@echo "  3. Enable proxy on port 8080"
	@echo "  4. Start proxy server"
	@echo
	@echo "Step 2: Route Traffic Through Proxy"
	@echo "  Set HTTP_PROXY environment variable:"
	@echo "    export HTTP_PROXY=http://localhost:8080"
	@echo
	@echo "Step 3: Generate Traffic"
	@echo "  Run: curl -v http://httpbin.org/get"
	@echo "  Or run this client normally"
	@echo
	@echo "Step 4: Analyze in ImHex"
	@echo "  - View captured HTTP headers in hex"
	@echo "  - Analyze binary representation of text protocols"
	@echo "  - Use ImHex patterns for HTTP parsing"
	@echo
	@echo "Press Enter to continue with normal client execution..."
	@read dummy
	./$(TARGET)

# Capture network traffic (requires root)
capture-traffic: $(TARGET)
	@echo "=== Network Traffic Capture ==="
	@echo "This captures packets while running the client"
	@echo "Note: Requires root privileges for packet capture"
	@echo
	@if [ "$$(id -u)" -eq 0 ]; then \
		echo "Starting packet capture..."; \
		tcpdump $(TCPDUMP_OPTS) & \
		TCPDUMP_PID=$$!; \
		sleep 2; \
		echo "Running client..."; \
		./$(TARGET); \
		sleep 2; \
		echo "Stopping capture..."; \
		kill $$TCPDUMP_PID 2>/dev/null; \
		echo "Capture saved to network_capture.pcap"; \
		echo "Analyze with: wireshark network_capture.pcap"; \
	else \
		echo "Run with sudo for packet capture: sudo make capture-traffic"; \
	fi

# Strace network system calls
trace-syscalls: $(TARGET)
	@echo "=== System Call Tracing ==="
	@echo "Tracing network-related system calls..."
	strace -e trace=network,write,read,close ./$(TARGET) 2>&1 | head -50

# Compare with curl
compare-with-curl:
	@echo "=== Comparing with curl ==="
	@echo "Our client request:"
	@echo "===================="
	./$(TARGET) 2>&1 | grep -A 20 "Sending HTTP request"
	@echo
	@echo "curl request:"
	@echo "============="
	curl -v http://httpbin.org/get 2>&1 | head -20

# Security analysis
security: $(TARGET)
	@echo "=== Network Security Analysis ==="
	@echo "Checking for security considerations..."
	@echo
	@echo "Buffer sizes:"
	@grep -n "BUFFER_SIZE\|char.*\[" $(SOURCE)
	@echo
	@echo "Network input validation:"
	@grep -n "read\|recv\|write\|send" $(SOURCE)
	@echo
	@echo "Potential vulnerabilities to check:"
	@echo "  - Buffer overflows in network input"
	@echo "  - Unvalidated hostname input"
	@echo "  - Missing certificate validation (HTTP vs HTTPS)"
	@echo "  - Unencrypted network communication"

# Create test server (simple Python server)
test-server:
	@echo "=== Starting Test Server ==="
	@echo "Starting simple HTTP server on port 8000..."
	@echo "Test with: ./client localhost /test 8000"
	@echo "Stop with Ctrl+C"
	python3 -m http.server 8000 || python -m SimpleHTTPServer 8000

# Performance benchmark
benchmark: $(TARGET)
	@echo "=== Network Performance Benchmark ==="
	@echo "Running 10 HTTP requests..."
	@time for i in $$(seq 1 10); do \
		echo "Request $$i..."; \
		./$(TARGET) >/dev/null 2>&1; \
	done

# Clean build artifacts
clean:
	@echo "Cleaning network client artifacts..."
	rm -f $(TARGET) *.o network_capture.pcap core
	@echo "Clean complete!"

# Help menu
help:
	@echo "Network Client Binary Analysis Targets:"
	@echo
	@echo "Building & Running:"
	@echo "  all            - Build the network client (default)"
	@echo "  run            - Build and run HTTP client"
	@echo "  run-custom     - Run with custom hostname/path/port"
	@echo
	@echo "Analysis:"
	@echo "  analyze        - Complete binary analysis"
	@echo "  info           - Basic binary information"
	@echo "  network-analysis - Network-specific analysis"
	@echo "  sections       - ELF structure analysis"
	@echo "  symbols        - Symbol table analysis"
	@echo "  strings        - Extract strings (network focus)"
	@echo "  disasm         - Disassemble main functions"
	@echo "  security       - Security vulnerability analysis"
	@echo
	@echo "ImHex Integration:"
	@echo "  imhex          - Open binary in ImHex"
	@echo "  proxy-demo     - Guide for ImHex proxy capture"
	@echo
	@echo "Network Tools:"
	@echo "  capture-traffic - Capture packets (requires root)"
	@echo "  trace-syscalls - Trace system calls"
	@echo "  compare-with-curl - Compare with curl output"
	@echo "  test-server    - Start local test server"
	@echo "  benchmark      - Performance testing"
	@echo
	@echo "Utilities:"
	@echo "  clean          - Remove build artifacts"
	@echo "  help           - Show this help"
	@echo
	@echo "Example workflow:"
	@echo "  make all proxy-demo"