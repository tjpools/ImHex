#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h>

// Custom file format structures for binary analysis
#pragma pack(1) // Ensure no padding for binary compatibility

typedef struct {
    char magic[4];           // File signature: "CLRY" 
    uint16_t version;        // Format version
    uint32_t file_size;      // Total file size in bytes
    uint32_t num_records;    // Number of data records
    uint32_t timestamp;      // Creation timestamp
    char description[32];    // File description
    uint32_t checksum;       // Simple checksum for integrity
} FileHeader;

typedef struct {
    uint32_t id;            // Record ID
    uint8_t type;           // Record type (1=text, 2=binary, 3=numeric)
    uint16_t data_length;   // Length of data field
    uint32_t flags;         // Various flags
    char data[];            // Variable length data
} DataRecord;

#pragma pack() // Restore default packing

// File operations
int create_sample_file(const char* filename);
int read_and_analyze_file(const char* filename);
int modify_file_header(const char* filename);
int extract_records(const char* filename, const char* output_prefix);
uint32_t calculate_checksum(const void* data, size_t length);
void print_hex_dump(const void* data, size_t length, const char* label);
void analyze_file_structure(const char* filename);

// Create a sample binary file with our custom format
int create_sample_file(const char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (!fp) {
        perror("Failed to create file");
        return -1;
    }

    printf("Creating sample file: %s\n", filename);
    
    // Prepare file header
    FileHeader header = {0};
    memcpy(header.magic, "CLRY", 4);
    header.version = 1;
    header.num_records = 3;
    header.timestamp = (uint32_t)time(NULL);
    strncpy(header.description, "Binary Analysis Demo File", 31);
    header.description[31] = '\0';

    // Write placeholder header (we'll update file_size and checksum later)
    fwrite(&header, sizeof(FileHeader), 1, fp);

    // Sample record 1: Text data
    printf("  Adding text record...\n");
    DataRecord* record1 = malloc(sizeof(DataRecord) + 50);
    record1->id = 1;
    record1->type = 1; // Text
    record1->data_length = 26;
    record1->flags = 0x00000001; // UTF-8 text flag
    memcpy(record1->data, "Hello from binary file!", 24);
    record1->data[24] = '\0';
    fwrite(record1, sizeof(DataRecord) + record1->data_length, 1, fp);
    free(record1);

    // Sample record 2: Binary data (some random bytes)
    printf("  Adding binary record...\n");
    DataRecord* record2 = malloc(sizeof(DataRecord) + 16);
    record2->id = 2;
    record2->type = 2; // Binary
    record2->data_length = 16;
    record2->flags = 0x00000002; // Binary data flag
    for (int i = 0; i < 16; i++) {
        record2->data[i] = (char)(i * 17 + 0x30); // Generate pattern
    }
    fwrite(record2, sizeof(DataRecord) + record2->data_length, 1, fp);
    free(record2);

    // Sample record 3: Numeric data
    printf("  Adding numeric record...\n");
    DataRecord* record3 = malloc(sizeof(DataRecord) + 8);
    record3->id = 3;
    record3->type = 3; // Numeric
    record3->data_length = 8;
    record3->flags = 0x00000004; // Double precision flag
    double value = 3.14159265359;
    memcpy(record3->data, &value, sizeof(double));
    fwrite(record3, sizeof(DataRecord) + record3->data_length, 1, fp);
    free(record3);

    // Update header with actual file size
    long file_size = ftell(fp);
    header.file_size = (uint32_t)file_size;

    // Calculate and update checksum (simple sum of all bytes except checksum field)
    fseek(fp, 0, SEEK_SET);
    uint8_t* buffer = malloc(file_size);
    fread(buffer, 1, file_size, fp);
    header.checksum = calculate_checksum(buffer + sizeof(FileHeader), file_size - sizeof(FileHeader));
    free(buffer);

    // Write final header
    fseek(fp, 0, SEEK_SET);
    fwrite(&header, sizeof(FileHeader), 1, fp);

    fclose(fp);
    printf("Sample file created successfully (%ld bytes)\n\n", file_size);
    return 0;
}

// Read and analyze the binary file structure
int read_and_analyze_file(const char* filename) {
    FILE* fp = fopen(filename, "rb");
    if (!fp) {
        perror("Failed to open file");
        return -1;
    }

    printf("Analyzing file: %s\n", filename);
    printf("=====================================\n");

    // Read and validate header
    FileHeader header;
    if (fread(&header, sizeof(FileHeader), 1, fp) != 1) {
        fprintf(stderr, "Failed to read file header\n");
        fclose(fp);
        return -1;
    }

    // Validate magic number
    if (memcmp(header.magic, "CLRY", 4) != 0) {
        fprintf(stderr, "Invalid file format (bad magic number)\n");
        fclose(fp);
        return -1;
    }

    printf("File Header Analysis:\n");
    printf("  Magic: %.4s (0x%02x%02x%02x%02x)\n", 
           header.magic, header.magic[0], header.magic[1], header.magic[2], header.magic[3]);
    printf("  Version: %u\n", header.version);
    printf("  File Size: %u bytes\n", header.file_size);
    printf("  Records: %u\n", header.num_records);
    printf("  Timestamp: %u (%s", header.timestamp, ctime((time_t*)&header.timestamp));
    printf("  Description: %.32s\n", header.description);
    printf("  Checksum: 0x%08x\n", header.checksum);

    print_hex_dump(&header, sizeof(FileHeader), "File Header");

    // Read and display records
    printf("\nRecord Analysis:\n");
    for (uint32_t i = 0; i < header.num_records; i++) {
        DataRecord record_header;
        if (fread(&record_header, sizeof(DataRecord), 1, fp) != 1) {
            fprintf(stderr, "Failed to read record %u header\n", i);
            break;
        }

        printf("  Record %u:\n", i + 1);
        printf("    ID: %u\n", record_header.id);
        printf("    Type: %u (%s)\n", record_header.type,
               record_header.type == 1 ? "Text" :
               record_header.type == 2 ? "Binary" :
               record_header.type == 3 ? "Numeric" : "Unknown");
        printf("    Data Length: %u bytes\n", record_header.data_length);
        printf("    Flags: 0x%08x\n", record_header.flags);

        // Read record data
        if (record_header.data_length > 0) {
            char* data = malloc(record_header.data_length + 1);
            if (fread(data, 1, record_header.data_length, fp) == record_header.data_length) {
                data[record_header.data_length] = '\0';

                switch (record_header.type) {
                    case 1: // Text
                        printf("    Text Data: \"%s\"\n", data);
                        break;
                    case 2: // Binary
                        printf("    Binary Data:\n");
                        print_hex_dump(data, record_header.data_length, "      ");
                        break;
                    case 3: // Numeric
                        if (record_header.data_length == sizeof(double)) {
                            double value;
                            memcpy(&value, data, sizeof(double));
                            printf("    Numeric Data: %f\n", value);
                        }
                        break;
                }
            }
            free(data);
        }
        printf("\n");
    }

    fclose(fp);
    return 0;
}

// Modify file header (demonstration of binary file manipulation)
int modify_file_header(const char* filename) {
    FILE* fp = fopen(filename, "r+b");
    if (!fp) {
        perror("Failed to open file for modification");
        return -1;
    }

    printf("Modifying file header in: %s\n", filename);

    FileHeader header;
    fread(&header, sizeof(FileHeader), 1, fp);

    // Modify description
    strncpy(header.description, "MODIFIED - Analysis Demo", 31);
    header.description[31] = '\0';

    // Update version
    header.version++;

    // Write back modified header
    fseek(fp, 0, SEEK_SET);
    fwrite(&header, sizeof(FileHeader), 1, fp);

    fclose(fp);
    printf("File header modified successfully\n\n");
    return 0;
}

// Extract individual records to separate files
int extract_records(const char* filename, const char* output_prefix) {
    FILE* fp = fopen(filename, "rb");
    if (!fp) {
        perror("Failed to open file for extraction");
        return -1;
    }

    printf("Extracting records from: %s\n", filename);

    FileHeader header;
    fread(&header, sizeof(FileHeader), 1, fp);

    for (uint32_t i = 0; i < header.num_records; i++) {
        DataRecord record_header;
        fread(&record_header, sizeof(DataRecord), 1, fp);

        char output_filename[256];
        snprintf(output_filename, sizeof(output_filename), "%s_record_%u.dat", output_prefix, i + 1);

        FILE* out_fp = fopen(output_filename, "wb");
        if (out_fp) {
            // Write record header
            fwrite(&record_header, sizeof(DataRecord), 1, out_fp);

            // Copy record data
            if (record_header.data_length > 0) {
                char* data = malloc(record_header.data_length);
                fread(data, 1, record_header.data_length, fp);
                fwrite(data, 1, record_header.data_length, out_fp);
                free(data);
            }

            fclose(out_fp);
            printf("  Extracted record %u to %s\n", i + 1, output_filename);
        }
    }

    fclose(fp);
    printf("Record extraction completed\n\n");
    return 0;
}

// Simple checksum calculation
uint32_t calculate_checksum(const void* data, size_t length) {
    uint32_t sum = 0;
    const uint8_t* bytes = (const uint8_t*)data;
    for (size_t i = 0; i < length; i++) {
        sum += bytes[i];
    }
    return sum;
}

// Hex dump utility for binary analysis
void print_hex_dump(const void* data, size_t length, const char* label) {
    const uint8_t* bytes = (const uint8_t*)data;
    printf("%s Hex Dump (%zu bytes):\n", label, length);
    
    for (size_t i = 0; i < length; i += 16) {
        printf("  %04zx: ", i);
        
        // Hex bytes
        for (size_t j = 0; j < 16; j++) {
            if (i + j < length) {
                printf("%02x ", bytes[i + j]);
            } else {
                printf("   ");
            }
        }
        
        printf(" |");
        
        // ASCII representation
        for (size_t j = 0; j < 16 && i + j < length; j++) {
            char c = bytes[i + j];
            printf("%c", (c >= 32 && c <= 126) ? c : '.');
        }
        
        printf("|\n");
    }
    printf("\n");
}

// Comprehensive file structure analysis
void analyze_file_structure(const char* filename) {
    struct stat st;
    if (stat(filename, &st) == 0) {
        printf("File System Analysis for: %s\n", filename);
        printf("  Size: %ld bytes\n", st.st_size);
        printf("  Modified: %s", ctime(&st.st_mtime));
        printf("  Permissions: %o\n", st.st_mode & 0777);
    }
}

int main(int argc, char* argv[]) {
    const char* filename = "sample_data.clry";
    const char* extract_prefix = "extracted";

    printf("C File Manipulation - Binary Analysis Demo\n");
    printf("=========================================\n\n");

    printf("This program demonstrates:\n");
    printf("- Custom binary file format creation\n");
    printf("- Binary file structure analysis\n");
    printf("- File header manipulation\n");
    printf("- Record extraction and processing\n");
    printf("- Hex dump analysis for ImHex integration\n\n");

    // Create sample file
    if (create_sample_file(filename) != 0) {
        return 1;
    }

    // Analyze file structure at OS level
    analyze_file_structure(filename);
    printf("\n");

    // Read and analyze the binary structure
    if (read_and_analyze_file(filename) != 0) {
        return 1;
    }

    // Demonstrate file modification
    if (modify_file_header(filename) != 0) {
        return 1;
    }

    // Show modified file
    printf("File after modification:\n");
    printf("========================\n");
    read_and_analyze_file(filename);

    // Extract individual records
    if (extract_records(filename, extract_prefix) != 0) {
        return 1;
    }

    printf("Binary Analysis Summary:\n");
    printf("========================\n");
    printf("1. Created custom binary file format (.clry)\n");
    printf("2. Demonstrated structured binary data layout\n");
    printf("3. Showed file modification techniques\n");
    printf("4. Extracted individual data records\n");
    printf("5. Generated hex dumps for analysis\n\n");

    printf("Next steps for ImHex analysis:\n");
    printf("1. Run 'make imhex' to open the binary file\n");
    printf("2. Create ImHex patterns for the file format\n");
    printf("3. Analyze the binary structure visually\n");
    printf("4. Compare original vs modified files\n");
    printf("5. Examine extracted record files\n\n");

    printf("Files created:\n");
    printf("- %s (main binary file)\n", filename);
    printf("- extracted_record_*.dat (individual records)\n");

    return 0;
}