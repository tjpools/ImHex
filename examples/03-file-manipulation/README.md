# File Manipulation Example

This example demonstrates advanced file I/O operations in C, focusing on binary file formats, structured data, and analysis techniques that integrate perfectly with ImHex.

## What You'll Learn

### Core Concepts
- **Binary File Format Design**: Creating custom file formats with headers and structured data
- **Packed Structures**: Using `#pragma pack(1)` for precise binary layout control
- **File I/O Operations**: Reading, writing, and modifying binary files efficiently
- **Data Type Handling**: Managing different data types (text, binary, numeric) in files
- **Integrity Checking**: Implementing checksums and validation mechanisms
- **Hex Analysis**: Understanding binary data representation and analysis

### Advanced Topics
- **Memory Management**: Dynamic allocation for variable-length records
- **File Positioning**: Using `fseek()` and `ftell()` for precise file navigation
- **Endianness Awareness**: Understanding byte order in binary formats
- **Cross-Platform Compatibility**: Writing portable binary file code
- **Error Handling**: Robust file operation error checking

## Custom Binary Format (.clry)

Our example creates a custom binary format with this structure:

```
FileHeader (56 bytes):
├── Magic Number: "CLRY" (4 bytes)
├── Version: uint16_t (2 bytes)
├── File Size: uint32_t (4 bytes)  
├── Record Count: uint32_t (4 bytes)
├── Timestamp: uint32_t (4 bytes)
├── Description: char[32] (32 bytes)
└── Checksum: uint32_t (4 bytes)

DataRecord (variable size):
├── Record ID: uint32_t (4 bytes)
├── Type: uint8_t (1 byte)
├── Data Length: uint16_t (2 bytes)
├── Flags: uint32_t (4 bytes)
└── Data: variable length
```

### Record Types
1. **Type 1 - Text**: UTF-8 text strings with null termination
2. **Type 2 - Binary**: Raw binary data for analysis
3. **Type 3 - Numeric**: IEEE 754 double-precision floating point

## Building and Running

```bash
# Build the program
make all

# Run and create binary files
make run

# Analyze with system tools
make analyze

# Open in ImHex (if installed)
make imhex

# Basic hex analysis
make hexdump
```

## Program Output

The program demonstrates several file operations:

1. **File Creation**: Creates `sample_data.clry` with structured binary data
2. **File Analysis**: Reads and parses the binary structure
3. **File Modification**: Updates header information in-place
4. **Record Extraction**: Extracts individual records to separate files
5. **Integrity Checking**: Validates checksums and file structure

## ImHex Integration

This example is designed to work seamlessly with ImHex:

### Analysis Steps
1. Run `make imhex` to open the binary file
2. The file will display the raw hex data
3. Create custom patterns to parse the structure
4. Use data inspector for numeric values
5. Compare original vs modified files

### ImHex Pattern Example
```cpp
// ImHex pattern for .clry files
struct FileHeader {
    char magic[4];
    u16 version;
    u32 file_size;
    u32 num_records;
    u32 timestamp;
    char description[32];
    u32 checksum;
} [[static]];

struct DataRecord {
    u32 id;
    u8 type;
    u16 data_length;
    u32 flags;
    char data[data_length];
};

FileHeader header @ 0x00;
DataRecord records[header.num_records] @ sizeof(FileHeader);
```

### Visual Analysis Features
- **Structure Highlighting**: See field boundaries clearly
- **Data Type Interpretation**: Automatic parsing of numeric values  
- **Hex/ASCII View**: Side-by-side hex and text representation
- **Search and Navigate**: Find patterns and jump to offsets
- **Comparison**: Compare original vs modified file versions

## Key Learning Points

### Binary File Design Principles
```c
#pragma pack(1)  // Eliminate padding for exact binary layout
typedef struct {
    char magic[4];      // Always include file signature
    uint16_t version;   // Version for format evolution
    uint32_t file_size; // Self-documenting file size
    // ... more fields
} FileHeader;
#pragma pack()  // Restore normal packing
```

### Error-Resistant File I/O
```c
FILE* fp = fopen(filename, "wb");
if (!fp) {
    perror("Failed to create file");
    return -1;
}
// Always check return values
if (fwrite(&header, sizeof(FileHeader), 1, fp) != 1) {
    fprintf(stderr, "Write failed\n");
    fclose(fp);
    return -1;
}
```

### Memory Management for Variable Data
```c
// Allocate for header + variable data
DataRecord* record = malloc(sizeof(DataRecord) + data_length);
record->data_length = data_length;
// Use the data field...
fwrite(record, sizeof(DataRecord) + record->data_length, 1, fp);
free(record);  // Clean up
```

## Real-World Applications

### File Formats You'll Understand
- **Image Files**: BMP, PNG, JPEG headers and structure
- **Executable Files**: ELF, PE format analysis
- **Database Files**: SQLite, custom database formats
- **Network Protocols**: Packet capture and analysis
- **Compression**: ZIP, TAR archive structures
- **Media Files**: MP3, MP4, AVI container formats

### Security Analysis
- **File Type Detection**: Identify files regardless of extension
- **Malware Analysis**: Parse suspicious binary files safely
- **Data Recovery**: Understand file system structures
- **Forensics**: Extract hidden data from file slack space

## Advanced Exercises

1. **Extend the Format**: Add compression using zlib
2. **Implement Encryption**: Add AES encryption to data records
3. **Create File System**: Build a simple filesystem in a file
4. **Network Integration**: Send binary files over network protocols
5. **Cross-Platform**: Test endianness and portability issues

## Integration with Other Examples

This builds on previous examples:
- **01-hello-world**: Basic C programming and compilation
- **02-network-client**: I/O operations and data handling
- **Next: 04-crypto-demo**: Will use these file formats for cryptographic analysis

## Troubleshooting

### Common Issues
```bash
# If ImHex is not installed
sudo dnf install imhex  # Fedora/RHEL
sudo apt install imhex  # Ubuntu/Debian

# For basic analysis without ImHex
make hexdump
hexdump -C sample_data.clry
strings sample_data.clry
```

### File Permissions
```bash
# If file creation fails
chmod 755 .  # Ensure write permissions
df -h .      # Check disk space
```

This example provides a solid foundation for understanding binary file manipulation, preparing you for advanced topics like cryptography, network protocols, and reverse engineering.