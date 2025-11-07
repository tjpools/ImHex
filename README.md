# C Binary Analysis with ImHex - Examples Collection

A comprehensive collection of C programs and binary analysis demonstrations using ImHex hex editor and command-line tools.

## Overview

This project provides a structured learning path for:
- Creating C programs of increasing complexity
- Compiling with GCC and analyzing build artifacts
- Using command-line binary analysis tools
- Exploring binaries with ImHex hex editor
- Understanding binary formats, networking, and security concepts

## Project Structure

```
Cclearly/
├── README.md                    # This overview and getting started guide
├── ImHex_Features_Guide.md      # Comprehensive ImHex capabilities reference  
├── EMERGENCE_PRINCIPLE.md       # Meta-documentation of collaborative emergence
├── Makefile                     # Master build system for all examples
└── examples/
    ├── 01-hello-world/          # Basic "Hello World!" program
    │   ├── hello.c              # Simple C program
    │   ├── Makefile             # Build and analysis automation
    │   └── README.md            # Hello World specific documentation
    ├── 02-network-client/       # Network programming example
    │   ├── client.c             # HTTP client implementation
    │   ├── Makefile             # Network analysis tools
    │   └── README.md            # Network analysis guide
    ├── 03-file-manipulation/    # File I/O and formats
    │   ├── file_ops.c           # File manipulation program
    │   ├── Makefile             # File format analysis
    │   └── README.md            # File format documentation
    └── 04-crypto-demo/          # Cryptography examples
        ├── crypto.c             # Encryption/hashing demo
        ├── Makefile             # Crypto analysis tools
        └── README.md            # Cryptographic analysis guide
```

## Learning Path

### 1. **Start Here: Hello World** (`examples/01-hello-world/`)
- Basic C compilation and linking
- ELF binary structure analysis
- Introduction to ImHex features
- Command-line binary tools

### 2. **Network Programming** (`examples/02-network-client/`)
- HTTP client implementation
- Network traffic analysis with ImHex proxy
- Protocol inspection and reverse engineering
- SSL/TLS traffic examination

### 3. **File Formats** (`examples/03-file-manipulation/`)
- File I/O operations in C with custom .clry format
- Binary file format creation and parsing
- Structured data records (text, binary, numeric)
- File header manipulation and integrity checking
- Record extraction and hex dump analysis

### 4. **Cryptography** (`examples/04-crypto-demo/`)
- Multiple encryption algorithms (XOR, Caesar, ROT13, simulated AES)
- Hash functions and integrity checking with collision analysis
- Security vulnerability demonstration and cryptanalysis
- Binary pattern recognition in encrypted vs plaintext data
- Entropy analysis and frequency analysis for security assessment

## Quick Start

### Prerequisites

```bash
# Fedora/RHEL/CentOS
sudo dnf install gcc imhex binutils openssl-devel curl-devel

# Ubuntu/Debian  
sudo apt install gcc imhex binutils libssl-dev libcurl4-openssl-dev

# Arch Linux
sudo pacman -S gcc imhex binutils openssl curl
```

### Master Build System

```bash
# Build all examples
make all

# Run specific example
make run-hello
make run-network
make run-file
make run-crypto

# Analyze all binaries
make analyze-all

# Open ImHex with specific binary
make imhex-hello
make imhex-network

# Clean everything
make clean-all
```

### Individual Example Usage

```bash
# Work with specific example
cd examples/01-hello-world
make all analyze imhex

# Each example has its own documentation
cat examples/01-hello-world/README.md
```

## Binary Analysis Results

### File Information
```
hello: ELF 64-bit LSB executable, x86-64, version 1 (SYSV), dynamically linked
Size: 12,568 bytes
Entry point: 0x400380
```

### Key Findings

1. **Compiler Optimization**: GCC optimized `printf("Hello World!\n")` to use `puts("Hello World!")` for better performance

2. **ELF Structure**: 
   - Magic bytes: `7F 45 4C 46` (ELF signature)
   - 13 program headers
   - 32 section headers

3. **Dynamic Dependencies**:
   - `/lib64/ld-linux-x86-64.so.2` (dynamic linker)
   - `libc.so.6` (C library)
   - GLIBC versions: 2.2.5, 2.34

4. **Sections of Interest**:
   - `.text` - Executable code
   - `.rodata` - Contains "Hello World!" string
   - `.data` - Initialized data
   - `.bss` - Uninitialized data

## ImHex Analysis

When you open the binary in ImHex, you can explore:

### 1. ELF Header
- Start at offset 0x00
- Look for the ELF magic: `7F 45 4C 46`
- Entry point address: `0x400380`

### 2. String Data
- Search for "Hello World!" in the hex view
- Located in the `.rodata` section
- ASCII representation visible in right panel

### 3. Machine Code
- The `.text` section contains x86-64 assembly instructions
- Entry point leads to program initialization code
- Your `main()` function is compiled to machine code

### 4. Symbol Table
- Function names like `main`, `puts`, `__libc_start_main`
- External library references
- Debug information (if compiled with `-g`)

## Educational Value

This demonstration shows:

1. **Compilation Process**: How C source becomes machine code
2. **Binary Structure**: Understanding ELF format
3. **Dynamic Linking**: How programs use shared libraries
4. **Optimization**: Compiler transformations for efficiency
5. **Reverse Engineering**: Tools for binary analysis

## Advanced Analysis Commands

```bash
# Disassemble the main function (Intel syntax)
objdump -d -M intel hello | grep -A 20 "<main>"

# Show all sections
readelf -S hello

# Display program headers
readelf -l hello

# Show dynamic symbols
nm -D hello

# Examine relocations
readelf -r hello
```

## ImHex Features to Explore

1. **Pattern Language**: Create custom parsers for binary formats
2. **Data Inspector**: View bytes as different data types
3. **Bookmarks**: Mark important offsets
4. **Diff Tool**: Compare different binaries
5. **Scripting**: Automate analysis tasks

## Learning Exercises

1. Modify the string and observe changes in the binary
2. Compile with different optimization levels (`-O0`, `-O1`, `-O2`, `-O3`)
3. Add debug symbols with `-g` flag
4. Strip the binary with `strip` command and compare
5. Create a statically linked version with `-static`

## ImHex Quick Tips

For detailed ImHex features, see `ImHex_Features_Guide.md`. Key things to try with our binary:

1. **Find the "Hello World!" String**: Search for the text in hex view
2. **Examine ELF Header**: Look for `7F 45 4C 46` magic bytes at offset 0x00
3. **Explore Sections**: Use the ELF pattern to parse section headers
4. **Disassemble Code**: View the machine code in the `.text` section
5. **Entropy Analysis**: See how random different parts of the file are

## Resources

- [ELF Format Specification](https://refspecs.linuxfoundation.org/elf/elf.pdf)
- [ImHex Documentation](https://imhex.werwolv.net/docs)
- [GCC Optimization Options](https://gcc.gnu.org/onlinedocs/gcc/Optimize-Options.html)
- [ImHex Pattern Database](https://github.com/WerWolv/ImHex-Patterns)

## Author

Created as a binary analysis demonstration project.