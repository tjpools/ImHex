# Cryptography Demo Example

This example demonstrates cryptographic algorithms, security analysis, and binary pattern recognition in encrypted data using ImHex for visual analysis.

## What You'll Learn

### Core Cryptographic Concepts
- **Symmetric Encryption**: XOR cipher, Caesar cipher, ROT13 encoding
- **Hash Functions**: Simple hash implementation and collision resistance
- **Key Generation**: Pseudo-random key generation and entropy
- **Security Analysis**: Frequency analysis, timing attacks, pattern recognition
- **Binary Cryptanalysis**: Identifying encrypted vs plaintext data

### Advanced Security Topics
- **Vulnerability Assessment**: Common cryptographic weaknesses
- **Entropy Analysis**: Measuring randomness in encrypted data
- **Side-Channel Analysis**: Timing and memory usage patterns
- **Cryptanalysis Techniques**: Breaking weak encryption methods
- **File Format Security**: Protecting binary file integrity

## Cryptographic Algorithms Demonstrated

### 1. XOR Cipher
```c
// Simple but demonstrates key concepts
void xor_encrypt_decrypt(const uint8_t* input, uint8_t* output, 
                        size_t length, const char* key);
```
- **Strength**: Fast, simple to implement
- **Weakness**: Vulnerable to known-plaintext attacks
- **Use Case**: Stream cipher foundation, obfuscation
- **ImHex Analysis**: Look for repeating key patterns

### 2. Caesar Cipher  
```c
// Character-based substitution cipher
void caesar_cipher(const char* input, char* output, int shift);
```
- **Strength**: Historical significance, easy to understand
- **Weakness**: Only 25 possible keys, frequency analysis
- **Use Case**: Educational, ROT13 variant
- **ImHex Analysis**: Character frequency distribution

### 3. ROT13 Encoding
```c
// Special case of Caesar cipher (shift = 13)
void rot13(const char* input, char* output);
```
- **Strength**: Self-inverse (encode = decode)
- **Weakness**: Not cryptographically secure
- **Use Case**: Text obfuscation, email encoding
- **ImHex Analysis**: ASCII pattern shifts

### 4. Simple Hash Function
```c
// FNV-1a inspired hash for integrity checking
uint32_t simple_hash(const uint8_t* data, size_t length);
```
- **Strength**: Fast, good distribution
- **Weakness**: Not cryptographically secure
- **Use Case**: Checksums, hash tables
- **ImHex Analysis**: Hash collision testing

## Building and Running

```bash
# Build the crypto demo
make all

# Run crypto operations
make run

# Comprehensive security analysis
make analyze

# Open in ImHex for visual analysis
make imhex

# Security vulnerability testing
make security

# Cryptanalysis challenges
make challenges
```

## Program Output Analysis

The program creates a structured crypto file with multiple encryption methods:

### File Structure
```
CRYPT_FILE_V1
SECTION_1
METHOD:XOR
[XOR encrypted data]
END_SECTION_1
SECTION_2
METHOD:CAESAR
[Caesar cipher data]
END_SECTION_2
...
INTEGRITY_HASH
[Hash value]
END_FILE
```

### Security Analysis Results
1. **File Entropy**: Measures randomness (0-8 bits/byte)
2. **Frequency Analysis**: Byte occurrence patterns
3. **Pattern Detection**: Method signatures and structure
4. **Timing Analysis**: Performance characteristics
5. **Memory Usage**: Resource consumption patterns

## ImHex Analysis Techniques

### Visual Cryptanalysis
1. **Entropy Visualization**: High entropy = encrypted, low = plaintext
2. **Pattern Recognition**: Repeated structures indicate weak encryption
3. **Byte Frequency**: Histogram shows distribution characteristics
4. **String Search**: Find method identifiers and plaintext leaks
5. **Comparison Mode**: Compare encrypted vs decrypted sections

### ImHex Crypto Workflow
```bash
# 1. Open the crypto file
make imhex

# 2. Enable entropy view
# View → Show Entropy Graph

# 3. Search for patterns
# Edit → Find → "METHOD:"

# 4. Bookmark different sections
# Right-click → Add Bookmark

# 5. Use data inspector
# View → Data Inspector (for hash values)
```

### Creating ImHex Patterns
```cpp
// ImHex pattern for crypto file analysis
struct CryptoSection {
    char section_header[10];  // "SECTION_X\n"
    char method_header[12];   // "METHOD:XXX\n"
    u8 encrypted_data[while(std::string::read_string($) != "END_SECTION")];
    char section_footer[13];  // "END_SECTION_X\n"
};

struct CryptoFile {
    char file_header[14];     // "CRYPT_FILE_V1\n"
    CryptoSection sections[4];
    char integrity_header[17]; // "INTEGRITY_HASH\n"
    u32 hash_value;
    char file_footer[9];      // "END_FILE\n"
} [[static]];

CryptoFile crypto_file @ 0x00;
```

## Cryptanalysis Challenges

### Challenge 1: Caesar Cipher Frequency Analysis
```bash
# Extract Caesar cipher section and analyze
grep -A 50 "METHOD:CAESAR" crypto_analysis.dat > caesar.dat
# Count letter frequencies to determine shift
```

### Challenge 2: XOR Key Recovery
```bash
# If you know partial plaintext, XOR with ciphertext
# Known: "Binary analysis" appears somewhere
# Find XOR key by comparing with encrypted section
```

### Challenge 3: Pattern-Based Method Detection
```bash
# Identify encryption methods without reading headers
# Use entropy, frequency, and pattern analysis
hexdump -C crypto_analysis.dat | less
```

### Challenge 4: Timing Side-Channel Analysis
```bash
# Compare execution times for different operations
time ./crypto  # Multiple runs
# Look for timing variations that leak information
```

## Security Vulnerabilities Demonstrated

### 1. XOR Cipher Weaknesses
- **Key Reuse**: Same key for multiple messages
- **Known Plaintext**: If plaintext known, key revealed
- **Short Keys**: Pattern repetition in long messages
- **Statistical Analysis**: Frequency patterns leak through

### 2. Caesar Cipher Attacks
- **Brute Force**: Only 25 possible shifts
- **Frequency Analysis**: English letter frequencies
- **Common Words**: "THE", "AND" patterns
- **Dictionary Attacks**: Known word patterns

### 3. Implementation Vulnerabilities
- **Memory Leaks**: Sensitive data in memory
- **Timing Attacks**: Variable execution times
- **Side Channels**: Cache timing, power consumption
- **Key Storage**: Hardcoded keys in binaries

## Real-World Applications

### File Format Security Analysis
- **Archive Files**: ZIP, RAR encryption analysis
- **Document Files**: PDF, Office password protection
- **Database Files**: SQLite, encrypted databases
- **Media Files**: Protected audio/video content

### Network Protocol Analysis  
- **TLS/SSL**: Certificate and handshake analysis
- **VPN Protocols**: IPSec, OpenVPN packet analysis
- **Custom Protocols**: Proprietary encryption schemes
- **Wireless Security**: WPA/WPA2 key analysis

### Malware Analysis
- **Packed Executables**: UPX, custom packers
- **Encrypted Payloads**: Shellcode obfuscation
- **Communication**: C&C server protocols
- **Persistence**: Encrypted configuration data

## Advanced Analysis Tools

### System Tools Integration
```bash
# Entropy analysis
ent crypto_analysis.dat

# Statistical analysis  
binwalk -E crypto_analysis.dat

# String extraction
strings -a crypto_analysis.dat

# Binary comparison
vbindiff file1.dat file2.dat
```

### Python Cryptanalysis Scripts
```python
# Example: Frequency analysis
def frequency_analysis(data):
    freq = {}
    for byte in data:
        freq[byte] = freq.get(byte, 0) + 1
    return sorted(freq.items(), key=lambda x: x[1], reverse=True)
```

## Performance Benchmarking

### Crypto Operation Timing
```bash
# Benchmark encryption speed
make benchmark

# Memory usage analysis
valgrind --tool=massif ./crypto

# CPU profiling
perf record ./crypto
perf report
```

### Optimization Techniques
- **Algorithm Selection**: Choose appropriate crypto for use case
- **Key Management**: Secure key derivation and storage
- **Memory Management**: Clear sensitive data after use
- **Side-Channel Protection**: Constant-time implementations

## Integration with Other Examples

This builds on previous examples:
- **01-hello-world**: Basic C programming and binary analysis
- **02-network-client**: I/O operations and data handling  
- **03-file-manipulation**: File formats and structured data
- **Extension**: Combines all concepts for security analysis

## Learning Exercises

### Beginner Level
1. Modify the XOR key and observe changes in encrypted output
2. Implement additional Caesar cipher shifts (ROT5, ROT47)
3. Create custom hash functions and test collision rates
4. Analyze entropy of different encryption methods

### Intermediate Level
1. Implement proper AES encryption using OpenSSL
2. Add digital signatures using RSA or ECDSA
3. Create key derivation functions (PBKDF2, scrypt)
4. Implement timing-safe string comparison

### Advanced Level
1. Build a complete cryptographic file format
2. Implement side-channel resistant algorithms
3. Create automated cryptanalysis tools
4. Develop secure communication protocols

## Security Best Practices

### Implementation Guidelines
- **Never implement production crypto yourself**
- **Use established libraries** (OpenSSL, libsodium)
- **Proper key management** with secure generation
- **Constant-time implementations** to prevent timing attacks
- **Secure memory handling** with explicit clearing

### Analysis Recommendations
- **Multiple analysis methods** (statistical, visual, automated)
- **Baseline comparisons** with known secure implementations
- **Entropy measurements** for randomness validation
- **Side-channel testing** for timing and memory leaks
- **Peer review** of cryptographic implementations

## Troubleshooting

### Common Issues
```bash
# Math library linking error
gcc ... -lm

# ImHex not available
sudo dnf install imhex  # Fedora
sudo apt install imhex  # Ubuntu

# Entropy tools missing
sudo dnf install ent    # Entropy calculator
pip install binwalk     # Binary analysis
```

### Analysis Problems
- **Low entropy in encrypted data**: Check algorithm implementation
- **Visible patterns**: May indicate weak key or short key reuse
- **Timing variations**: Consider constant-time implementations
- **Memory leaks**: Use valgrind to find sensitive data in memory

This crypto demo provides comprehensive cryptographic education while demonstrating real-world security analysis techniques with ImHex integration.