# Master Makefile for C Binary Analysis Examples Collection
# Manages building and analysis of all example programs

.PHONY: all clean help list run-% imhex-% analyze-% clean-%

# Example directories
EXAMPLES := 01-hello-world 02-network-client 03-file-manipulation 04-crypto-demo
EXAMPLE_DIRS := $(addprefix examples/,$(EXAMPLES))

# Colors for output
BLUE := \033[34m
GREEN := \033[32m
YELLOW := \033[33m
RED := \033[31m
NC := \033[0m # No Color

# Default target
all: banner build-all
	@echo "$(GREEN)✓ All examples built successfully!$(NC)"
	@echo "Use 'make help' to see available commands"

banner:
	@echo "$(BLUE)"
	@echo "╔══════════════════════════════════════════════════════════════════════════════════╗"
	@echo "║                    C Binary Analysis with ImHex - Examples Collection            ║"
	@echo "║                                                                                  ║"
	@echo "║  A comprehensive learning path for binary analysis, reverse engineering,         ║"
	@echo "║  and security research using ImHex and command-line tools.                      ║"
	@echo "╚══════════════════════════════════════════════════════════════════════════════════╝"
	@echo "$(NC)"

# Build all examples
build-all:
	@echo "$(YELLOW)Building all examples...$(NC)"
	@for dir in $(EXAMPLE_DIRS); do \
		if [ -f "$$dir/Makefile" ]; then \
			echo "$(BLUE)Building $$dir...$(NC)"; \
			$(MAKE) -C $$dir all || exit 1; \
		fi; \
	done

# List available examples
list:
	@echo "$(GREEN)Available Examples:$(NC)"
	@echo "  01-hello-world     - Basic C program and ELF analysis"
	@echo "  02-network-client  - HTTP client and network traffic analysis"
	@echo "  03-file-manipulation - File I/O and binary format parsing"
	@echo "  04-crypto-demo     - Cryptography and security analysis"
	@echo ""
	@echo "$(YELLOW)Usage Examples:$(NC)"
	@echo "  make run-hello          # Build and run hello world"
	@echo "  make analyze-network    # Analyze network client binary"
	@echo "  make imhex-crypto       # Open crypto demo in ImHex"

# Run specific examples
run-hello: examples/01-hello-world
	@echo "$(GREEN)Running Hello World example...$(NC)"
	$(MAKE) -C examples/01-hello-world run

run-network: examples/02-network-client
	@echo "$(GREEN)Running Network Client example...$(NC)"
	$(MAKE) -C examples/02-network-client run

run-file: examples/03-file-manipulation  
	@echo "$(GREEN)Running File Manipulation example...$(NC)"
	$(MAKE) -C examples/03-file-manipulation run

run-crypto: examples/04-crypto-demo
	@echo "$(GREEN)Running Crypto Demo example...$(NC)"
	$(MAKE) -C examples/04-crypto-demo run

# ImHex analysis for specific examples
imhex-hello: examples/01-hello-world
	@echo "$(GREEN)Opening Hello World binary in ImHex...$(NC)"
	$(MAKE) -C examples/01-hello-world imhex

imhex-network: examples/02-network-client
	@echo "$(GREEN)Opening Network Client binary in ImHex...$(NC)"  
	$(MAKE) -C examples/02-network-client imhex

imhex-file: examples/03-file-manipulation
	@echo "$(GREEN)Opening File Manipulation binary in ImHex...$(NC)"
	$(MAKE) -C examples/03-file-manipulation imhex

imhex-crypto: examples/04-crypto-demo
	@echo "$(GREEN)Opening Crypto Demo binary in ImHex...$(NC)"
	$(MAKE) -C examples/04-crypto-demo imhex

# Analysis for specific examples
analyze-hello: examples/01-hello-world
	@echo "$(GREEN)Analyzing Hello World binary...$(NC)"
	$(MAKE) -C examples/01-hello-world analyze

analyze-network: examples/02-network-client
	@echo "$(GREEN)Analyzing Network Client binary...$(NC)"
	$(MAKE) -C examples/02-network-client analyze

analyze-file: examples/03-file-manipulation
	@echo "$(GREEN)Analyzing File Manipulation binary...$(NC)"
	$(MAKE) -C examples/03-file-manipulation analyze

analyze-crypto: examples/04-crypto-demo
	@echo "$(GREEN)Analyzing Crypto Demo binary...$(NC)"
	$(MAKE) -C examples/04-crypto-demo analyze

# Analyze all examples
analyze-all: build-all
	@echo "$(YELLOW)Running analysis on all examples...$(NC)"
	@for dir in $(EXAMPLE_DIRS); do \
		if [ -f "$$dir/Makefile" ]; then \
			echo "$(BLUE)Analyzing $$dir...$(NC)"; \
			$(MAKE) -C $$dir analyze; \
		fi; \
	done

# Compare all binaries
compare-all: build-all
	@echo "$(YELLOW)Comparing all example binaries...$(NC)"
	@echo "$(GREEN)File sizes:$(NC)"
	@find examples -name "*.c" -o -name "hello" -o -name "client" -o -name "file_ops" -o -name "crypto" | \
		grep -E '\.(c|o)$$|hello$$|client$$|file_ops$$|crypto$$' | \
		xargs -I {} sh -c 'if [ -f "{}" ]; then ls -lh "{}"; fi' | \
		sort -k5 -h
	@echo ""
	@echo "$(GREEN)String counts:$(NC)"
	@find examples -type f -executable | \
		xargs -I {} sh -c 'echo "{}: $$(strings "{}" 2>/dev/null | wc -l) strings"'

# Security analysis for all examples
security-all: build-all
	@echo "$(YELLOW)Security analysis for all examples...$(NC)"
	@for dir in $(EXAMPLE_DIRS); do \
		if [ -f "$$dir/Makefile" ]; then \
			echo "$(BLUE)Security analysis for $$dir...$(NC)"; \
			$(MAKE) -C $$dir security 2>/dev/null || echo "Security target not available"; \
		fi; \
	done

# Open ImHex features guide
imhex-guide:
	@echo "$(GREEN)Opening ImHex Features Guide...$(NC)"
	@if command -v code >/dev/null 2>&1; then \
		code ImHex_Features_Guide.md; \
	elif command -v gedit >/dev/null 2>&1; then \
		gedit ImHex_Features_Guide.md & \
	else \
		less ImHex_Features_Guide.md; \
	fi

# View emergence principle documentation
emergence:
	@echo "$(GREEN)Opening Emergence Principle Documentation...$(NC)"
	@echo "$(YELLOW)This documents the meta-conversation about collaborative emergence$(NC)"
	@if command -v code >/dev/null 2>&1; then \
		code EMERGENCE_PRINCIPLE.md; \
	elif command -v gedit >/dev/null 2>&1; then \
		gedit EMERGENCE_PRINCIPLE.md & \
	else \
		less EMERGENCE_PRINCIPLE.md; \
	fi

# Create new example template
new-example:
	@read -p "Enter example name (e.g., 05-my-example): " name; \
	if [ ! -d "examples/$$name" ]; then \
		mkdir -p "examples/$$name"; \
		echo "Created examples/$$name/"; \
		echo "Don't forget to update this Makefile's EXAMPLES list!"; \
	else \
		echo "Example $$name already exists!"; \
	fi

# Setup development environment
setup:
	@echo "$(YELLOW)Checking development environment...$(NC)"
	@echo "$(BLUE)Checking required tools...$(NC)"
	@command -v gcc >/dev/null 2>&1 || (echo "$(RED)✗ GCC not found$(NC)" && exit 1)
	@echo "$(GREEN)✓ GCC compiler found$(NC)"
	@command -v imhex >/dev/null 2>&1 || (echo "$(RED)✗ ImHex not found$(NC)" && exit 1)
	@echo "$(GREEN)✓ ImHex hex editor found$(NC)"
	@command -v readelf >/dev/null 2>&1 || (echo "$(RED)✗ binutils not found$(NC)" && exit 1)
	@echo "$(GREEN)✓ Binary analysis tools found$(NC)"
	@echo "$(GREEN)✓ Environment ready for binary analysis!$(NC)"

# Clean specific examples
clean-hello:
	$(MAKE) -C examples/01-hello-world clean

clean-network:
	$(MAKE) -C examples/02-network-client clean

clean-file:
	$(MAKE) -C examples/03-file-manipulation clean

clean-crypto:
	$(MAKE) -C examples/04-crypto-demo clean

# Clean all examples
clean-all:
	@echo "$(YELLOW)Cleaning all examples...$(NC)"
	@for dir in $(EXAMPLE_DIRS); do \
		if [ -f "$$dir/Makefile" ]; then \
			echo "$(BLUE)Cleaning $$dir...$(NC)"; \
			$(MAKE) -C $$dir clean; \
		fi; \
	done
	@echo "$(GREEN)✓ All examples cleaned!$(NC)"

# Shorter alias for clean-all
clean: clean-all

# Generate project documentation
docs:
	@echo "$(YELLOW)Generating project documentation...$(NC)"
	@echo "# Binary Analysis Examples - Auto-generated Summary" > EXAMPLES_SUMMARY.md
	@echo "Generated on: $$(date)" >> EXAMPLES_SUMMARY.md
	@echo "" >> EXAMPLES_SUMMARY.md
	@for dir in $(EXAMPLE_DIRS); do \
		if [ -f "$$dir/README.md" ]; then \
			echo "## $$(basename $$dir)" >> EXAMPLES_SUMMARY.md; \
			head -n 10 "$$dir/README.md" | tail -n +2 >> EXAMPLES_SUMMARY.md; \
			echo "" >> EXAMPLES_SUMMARY.md; \
		fi; \
	done
	@echo "$(GREEN)✓ Documentation generated: EXAMPLES_SUMMARY.md$(NC)"

# Interactive menu
menu:
	@echo "$(BLUE)C Binary Analysis Examples - Interactive Menu$(NC)"
	@echo "1) List examples"
	@echo "2) Build all examples" 
	@echo "3) Run Hello World"
	@echo "4) Analyze with ImHex"
	@echo "5) View ImHex guide"
	@echo "6) Setup environment"
	@echo "7) Clean all"
	@echo "0) Exit"
	@read -p "Choose option [0-7]: " choice; \
	case $$choice in \
		1) $(MAKE) list ;; \
		2) $(MAKE) build-all ;; \
		3) $(MAKE) run-hello ;; \
		4) $(MAKE) imhex-hello ;; \
		5) $(MAKE) imhex-guide ;; \
		6) $(MAKE) setup ;; \
		7) $(MAKE) clean-all ;; \
		0) echo "Goodbye!" ;; \
		*) echo "Invalid option" ;; \
	esac

# Help menu
help:
	@echo "$(BLUE)C Binary Analysis Examples Collection$(NC)"
	@echo ""
	@echo "$(YELLOW)Main Commands:$(NC)"
	@echo "  make all           - Build all examples"
	@echo "  make list          - Show available examples"
	@echo "  make setup         - Check development environment"
	@echo "  make menu          - Interactive menu"
	@echo "  make clean         - Clean all build artifacts"
	@echo ""
	@echo "$(YELLOW)Example-Specific Commands:$(NC)"
	@echo "  make run-<name>    - Build and run specific example"
	@echo "  make analyze-<name> - Analyze specific binary"
	@echo "  make imhex-<name>  - Open specific binary in ImHex"
	@echo "  make clean-<name>  - Clean specific example"
	@echo ""
	@echo "$(YELLOW)Analysis Commands:$(NC)"
	@echo "  make analyze-all   - Analyze all binaries"
	@echo "  make compare-all   - Compare all binaries"
	@echo "  make security-all  - Security analysis of all binaries"
	@echo ""
	@echo "$(YELLOW)Documentation:$(NC)"
	@echo "  make imhex-guide   - View comprehensive ImHex guide"  
	@echo "  make emergence     - View emergence principle documentation"
	@echo "  make docs          - Generate project documentation"
	@echo ""
	@echo "$(YELLOW)Examples Available:$(NC)"
	@$(MAKE) --no-print-directory list