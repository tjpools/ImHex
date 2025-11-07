# Hello World - Basic C Binary Analysis

The foundational example demonstrating basic C compilation and binary analysis techniques.

## Overview

This simple "Hello World!" program introduces:
- Basic C compilation with GCC
- ELF binary structure analysis  
- Introduction to ImHex hex editor
- Command-line binary analysis tools

## Program Details

```c
#include <stdio.h>

int main() {
    printf("Hello World!\n");
    return 0;
}
```

## Key Learning Points

### 1. **Compiler Optimization**
GCC automatically optimized `printf("Hello World!\n")` to use `puts("Hello World!")` for better performance.

### 2. **ELF Structure**
- Magic bytes: `7F 45 4C 46` (ELF signature)
- Entry point: `0x400380`
- 13 program headers, 32 section headers
- Size: ~12KB despite simple program

### 3. **Dynamic Linking**
- Links to `/lib64/ld-linux-x86-64.so.2` (dynamic linker)
- Uses `libc.so.6` (C standard library)
- GLIBC version dependencies: 2.2.5, 2.34

## Build and Analysis

```bash
# Build the program
make

# Run the program  
make run

# Complete analysis
make analyze

# Open in ImHex
make imhex

# View disassembly (Intel syntax)
make disasm
```

## What to Look For in ImHex

1. **ELF Header**: Start at offset 0x00, look for `7F 45 4C 46`
2. **String Data**: Search for "Hello World!" in the hex view
3. **Machine Code**: The `.text` section contains compiled assembly
4. **Sections**: Use ELF pattern to parse section headers

## Analysis Results

### Disassembly (Intel Syntax)
```asm
0000000000400466 <main>:
  400466:       push   rbp
  400467:       mov    rbp,rsp
  40046a:       mov    edi,0x401178      ; Address of "Hello World!"
  40046f:       call   400370 <puts@plt> ; Optimized to puts()
  400474:       mov    eax,0x0           ; Return 0
  400479:       pop    rbp
  40047a:       ret
```

### String Analysis
The program contains various strings including:
- "Hello World!" (our output)
- GCC version information
- Dynamic library references
- Section names and symbols

## Next Steps

After mastering this example:
1. Try different optimization levels (`make optimize`)
2. Create debug version (`make debug`) 
3. Compare with static linking (`make static`)
4. Move on to the network client example

This foundational example prepares you for more complex binary analysis tasks in subsequent examples.