#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h>
#include <math.h>

// Simple implementations for educational purposes
// Note: These are NOT production-ready cryptographic implementations
// Real applications should use established libraries like OpenSSL

// XOR cipher for basic encryption demonstration
void xor_encrypt_decrypt(const uint8_t* input, uint8_t* output, size_t length, const char* key) {
    size_t key_len = strlen(key);
    for (size_t i = 0; i < length; i++) {
        output[i] = input[i] ^ key[i % key_len];
    }
}

// Simple Caesar cipher for character-based encryption
void caesar_cipher(const char* input, char* output, int shift) {
    size_t len = strlen(input);
    for (size_t i = 0; i < len; i++) {
        char c = input[i];
        if (c >= 'A' && c <= 'Z') {
            output[i] = ((c - 'A' + shift) % 26) + 'A';
        } else if (c >= 'a' && c <= 'z') {
            output[i] = ((c - 'a' + shift) % 26) + 'a';
        } else {
            output[i] = c;
        }
    }
    output[len] = '\0';
}

// Simple hash function (educational - not cryptographically secure)
uint32_t simple_hash(const uint8_t* data, size_t length) {
    uint32_t hash = 0x811c9dc5; // FNV-1a offset basis
    for (size_t i = 0; i < length; i++) {
        hash ^= data[i];
        hash *= 0x01000193; // FNV-1a prime
    }
    return hash;
}

// ROT13 encoding/decoding
void rot13(const char* input, char* output) {
    size_t len = strlen(input);
    for (size_t i = 0; i < len; i++) {
        char c = input[i];
        if (c >= 'A' && c <= 'Z') {
            output[i] = ((c - 'A' + 13) % 26) + 'A';
        } else if (c >= 'a' && c <= 'z') {
            output[i] = ((c - 'a' + 13) % 26) + 'a';
        } else {
            output[i] = c;
        }
    }
    output[len] = '\0';
}

// Generate pseudo-random key
void generate_key(uint8_t* key, size_t length, uint32_t seed) {
    srand(seed);
    for (size_t i = 0; i < length; i++) {
        key[i] = rand() & 0xFF;
    }
}

// Hex dump utility for crypto analysis
void print_hex_data(const uint8_t* data, size_t length, const char* label) {
    printf("%s (%zu bytes):\n", label, length);
    for (size_t i = 0; i < length; i += 16) {
        printf("  %04zx: ", i);
        
        // Hex bytes
        for (size_t j = 0; j < 16; j++) {
            if (i + j < length) {
                printf("%02x ", data[i + j]);
            } else {
                printf("   ");
            }
        }
        
        printf(" |");
        
        // ASCII representation
        for (size_t j = 0; j < 16 && i + j < length; j++) {
            uint8_t c = data[i + j];
            printf("%c", (c >= 32 && c <= 126) ? c : '.');
        }
        
        printf("|\n");
    }
    printf("\n");
}

// Create encrypted binary file for analysis
int create_crypto_file(const char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (!fp) {
        perror("Failed to create crypto file");
        return -1;
    }

    printf("Creating cryptographic analysis file: %s\n", filename);
    
    // Original plaintext data
    const char* messages[] = {
        "This is a secret message for cryptographic analysis!",
        "Binary analysis with ImHex reveals encryption patterns.",
        "XOR cipher is simple but demonstrates basic concepts.",
        "Real cryptography uses much more sophisticated algorithms."
    };
    
    const char* xor_key = "CRYPTO_KEY_2025";
    uint8_t aes_like_key[16];
    generate_key(aes_like_key, 16, 0x12345678);
    
    // Write file header
    fprintf(fp, "CRYPT_FILE_V1\n");
    
    for (int i = 0; i < 4; i++) {
        size_t msg_len = strlen(messages[i]);
        
        // Write section header
        fprintf(fp, "SECTION_%d\n", i + 1);
        
        // Different encryption methods for each message
        switch (i) {
            case 0: { // XOR encryption
                fprintf(fp, "METHOD:XOR\n");
                uint8_t* encrypted = malloc(msg_len);
                xor_encrypt_decrypt((uint8_t*)messages[i], encrypted, msg_len, xor_key);
                fwrite(encrypted, 1, msg_len, fp);
                free(encrypted);
                break;
            }
            
            case 1: { // Caesar cipher
                fprintf(fp, "METHOD:CAESAR\n");
                char* encrypted = malloc(msg_len + 1);
                caesar_cipher(messages[i], encrypted, 7);
                fwrite(encrypted, 1, msg_len, fp);
                free(encrypted);
                break;
            }
            
            case 2: { // ROT13
                fprintf(fp, "METHOD:ROT13\n");
                char* encrypted = malloc(msg_len + 1);
                rot13(messages[i], encrypted);
                fwrite(encrypted, 1, msg_len, fp);
                free(encrypted);
                break;
            }
            
            case 3: { // Simulated AES-like (actually XOR with different key)
                fprintf(fp, "METHOD:AES_SIM\n");
                uint8_t* encrypted = malloc(msg_len);
                // Use generated key as XOR key (simulation only)
                for (size_t j = 0; j < msg_len; j++) {
                    encrypted[j] = messages[i][j] ^ aes_like_key[j % 16];
                }
                fwrite(encrypted, 1, msg_len, fp);
                free(encrypted);
                break;
            }
        }
        
        fprintf(fp, "\nEND_SECTION_%d\n", i + 1);
    }
    
    // Add hash section for integrity
    fprintf(fp, "INTEGRITY_HASH\n");
    uint32_t file_hash = simple_hash((uint8_t*)"CRYPTO_DEMO_2025", 16);
    fwrite(&file_hash, sizeof(uint32_t), 1, fp);
    fprintf(fp, "\nEND_FILE\n");
    
    fclose(fp);
    printf("Crypto file created successfully\n\n");
    return 0;
}

// Analyze and decrypt the crypto file
int analyze_crypto_file(const char* filename) {
    FILE* fp = fopen(filename, "rb");
    if (!fp) {
        perror("Failed to open crypto file");
        return -1;
    }

    printf("Analyzing cryptographic file: %s\n", filename);
    printf("==========================================\n");

    // Read entire file for analysis
    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    
    uint8_t* file_data = malloc(file_size + 1);
    fread(file_data, 1, file_size, fp);
    file_data[file_size] = '\0';
    fclose(fp);

    printf("File size: %ld bytes\n", file_size);
    print_hex_data(file_data, file_size > 256 ? 256 : file_size, "File Header (first 256 bytes)");

    // Demonstrate frequency analysis
    printf("Frequency Analysis:\n");
    int byte_counts[256] = {0};
    for (long i = 0; i < file_size; i++) {
        byte_counts[file_data[i]]++;
    }
    
    printf("Most frequent bytes:\n");
    for (int i = 0; i < 256; i++) {
        if (byte_counts[i] > file_size / 100) { // Show bytes that appear > 1%
            printf("  0x%02x ('%c'): %d occurrences (%.1f%%)\n", 
                   i, (i >= 32 && i <= 126) ? i : '.', 
                   byte_counts[i], 
                   (byte_counts[i] * 100.0) / file_size);
        }
    }
    printf("\n");

    // Entropy analysis (simplified)
    double entropy = 0.0;
    for (int i = 0; i < 256; i++) {
        if (byte_counts[i] > 0) {
            double p = (double)byte_counts[i] / file_size;
            entropy -= p * (log(p) / log(2.0));
        }
    }
    printf("File entropy: %.3f bits per byte\n", entropy);
    printf("(8.0 = perfectly random, lower = more predictable)\n\n");

    // Pattern detection
    printf("Pattern Analysis:\n");
    char* file_str = (char*)file_data;
    if (strstr(file_str, "METHOD:XOR")) {
        printf("✓ XOR encryption section detected\n");
    }
    if (strstr(file_str, "METHOD:CAESAR")) {
        printf("✓ Caesar cipher section detected\n");
    }
    if (strstr(file_str, "METHOD:ROT13")) {
        printf("✓ ROT13 encoding section detected\n");
    }
    if (strstr(file_str, "METHOD:AES_SIM")) {
        printf("✓ Simulated AES section detected\n");
    }
    if (strstr(file_str, "INTEGRITY_HASH")) {
        printf("✓ Integrity hash section found\n");
    }

    free(file_data);
    printf("\n");
    return 0;
}

// Demonstrate cryptographic operations
void demonstrate_crypto_operations() {
    printf("Cryptographic Operations Demonstration\n");
    printf("=====================================\n");

    const char* plaintext = "Hello Crypto World!";
    printf("Original plaintext: \"%s\"\n", plaintext);
    printf("Length: %zu bytes\n\n", strlen(plaintext));

    // XOR demonstration
    printf("1. XOR Cipher:\n");
    const char* xor_key = "SECRET";
    uint8_t* xor_encrypted = malloc(strlen(plaintext));
    xor_encrypt_decrypt((uint8_t*)plaintext, xor_encrypted, strlen(plaintext), xor_key);
    printf("   Key: \"%s\"\n", xor_key);
    print_hex_data(xor_encrypted, strlen(plaintext), "   Encrypted");
    
    uint8_t* xor_decrypted = malloc(strlen(plaintext) + 1);
    xor_encrypt_decrypt(xor_encrypted, xor_decrypted, strlen(plaintext), xor_key);
    xor_decrypted[strlen(plaintext)] = '\0';
    printf("   Decrypted: \"%s\"\n\n", (char*)xor_decrypted);
    free(xor_encrypted);
    free(xor_decrypted);

    // Caesar cipher demonstration
    printf("2. Caesar Cipher (shift +7):\n");
    char* caesar_encrypted = malloc(strlen(plaintext) + 1);
    caesar_cipher(plaintext, caesar_encrypted, 7);
    printf("   Encrypted: \"%s\"\n", caesar_encrypted);
    
    char* caesar_decrypted = malloc(strlen(plaintext) + 1);
    caesar_cipher(caesar_encrypted, caesar_decrypted, -7);
    printf("   Decrypted: \"%s\"\n\n", caesar_decrypted);
    free(caesar_encrypted);
    free(caesar_decrypted);

    // ROT13 demonstration
    printf("3. ROT13 Encoding:\n");
    char* rot13_encoded = malloc(strlen(plaintext) + 1);
    rot13(plaintext, rot13_encoded);
    printf("   Encoded: \"%s\"\n", rot13_encoded);
    
    char* rot13_decoded = malloc(strlen(plaintext) + 1);
    rot13(rot13_encoded, rot13_decoded);
    printf("   Decoded: \"%s\"\n\n", rot13_decoded);
    free(rot13_encoded);
    free(rot13_decoded);

    // Hash demonstration
    printf("4. Simple Hash Function:\n");
    uint32_t hash1 = simple_hash((uint8_t*)plaintext, strlen(plaintext));
    uint32_t hash2 = simple_hash((uint8_t*)"Hello Crypto World?", 19); // One char different
    printf("   Hash of \"%s\": 0x%08x\n", plaintext, hash1);
    printf("   Hash of \"Hello Crypto World?\": 0x%08x\n", hash2);
    printf("   Hash difference demonstrates avalanche effect\n\n");

    // Key generation demonstration
    printf("5. Pseudo-Random Key Generation:\n");
    uint8_t key1[16], key2[16];
    generate_key(key1, 16, 0x12345678);
    generate_key(key2, 16, 0x12345679);
    print_hex_data(key1, 16, "   Key with seed 0x12345678");
    print_hex_data(key2, 16, "   Key with seed 0x12345679");
}

// Security analysis demonstration
void security_analysis_demo() {
    printf("Security Analysis Techniques\n");
    printf("============================\n");

    printf("1. Vulnerability: XOR with repeated key\n");
    const char* msg1 = "This is message one";
    const char* msg2 = "This is message two";
    const char* key = "KEY";
    
    uint8_t* enc1 = malloc(strlen(msg1));
    uint8_t* enc2 = malloc(strlen(msg2));
    xor_encrypt_decrypt((uint8_t*)msg1, enc1, strlen(msg1), key);
    xor_encrypt_decrypt((uint8_t*)msg2, enc2, strlen(msg2), key);
    
    printf("   Encrypted message 1: ");
    for (size_t i = 0; i < strlen(msg1); i++) printf("%02x ", enc1[i]);
    printf("\n   Encrypted message 2: ");
    for (size_t i = 0; i < strlen(msg2); i++) printf("%02x ", enc2[i]);
    
    // Demonstrate XOR attack
    printf("\n   XOR of two ciphertexts: ");
    size_t min_len = strlen(msg1) < strlen(msg2) ? strlen(msg1) : strlen(msg2);
    for (size_t i = 0; i < min_len; i++) {
        printf("%02x ", enc1[i] ^ enc2[i]);
    }
    printf("\n   This reveals the XOR of plaintexts (key cancels out)\n\n");
    
    free(enc1);
    free(enc2);

    printf("2. Caesar Cipher Frequency Analysis:\n");
    const char* caesar_text = "Wkh Txlfn Eurzq Ira Mxpsv Ryhu Wkh Odcb Grj";
    printf("   Ciphertext: \"%s\"\n", caesar_text);
    
    // Count letter frequencies
    int freq[26] = {0};
    for (size_t i = 0; i < strlen(caesar_text); i++) {
        char c = caesar_text[i];
        if (c >= 'A' && c <= 'Z') {
            freq[c - 'A']++;
        }
    }
    
    printf("   Most frequent letters: ");
    for (int shift = 0; shift < 26; shift++) {
        if (freq[shift] > 2) {
            printf("%c(%d) ", 'A' + shift, freq[shift]);
        }
    }
    printf("\n   Knowing 'E' is most frequent in English, try different shifts\n\n");
    
    printf("3. Timing Analysis (Simulated):\n");
    clock_t start = clock();
    for (int i = 0; i < 100000; i++) {
        simple_hash((uint8_t*)"test data", 9);
    }
    clock_t end = clock();
    double cpu_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("   100,000 hash operations took %f seconds\n", cpu_time);
    printf("   Timing attacks can reveal information about secret data\n\n");
}

int main(int argc, char* argv[]) {
    (void)argc; // Suppress unused parameter warning
    (void)argv;
    
    const char* crypto_filename = "crypto_analysis.dat";

    printf("C Cryptography - Binary Analysis Demo\n");
    printf("====================================\n\n");

    printf("This program demonstrates:\n");
    printf("- Various encryption algorithms (XOR, Caesar, ROT13)\n");
    printf("- Hash functions and integrity checking\n");
    printf("- Cryptographic file format creation\n");
    printf("- Security analysis techniques\n");
    printf("- Binary pattern analysis for crypto data\n\n");

    // Create cryptographic file for analysis
    if (create_crypto_file(crypto_filename) != 0) {
        return 1;
    }

    // Demonstrate basic crypto operations
    demonstrate_crypto_operations();

    // Analyze the created file
    if (analyze_crypto_file(crypto_filename) != 0) {
        return 1;
    }

    // Security analysis demonstration
    security_analysis_demo();

    printf("Cryptographic Analysis Summary:\n");
    printf("===============================\n");
    printf("1. Created crypto file with multiple encryption methods\n");
    printf("2. Demonstrated encryption/decryption operations\n");
    printf("3. Performed frequency analysis on binary data\n");
    printf("4. Calculated file entropy for randomness assessment\n");
    printf("5. Showed common cryptographic vulnerabilities\n\n");

    printf("Next steps for ImHex analysis:\n");
    printf("1. Run 'make imhex' to open the crypto file\n");
    printf("2. Look for patterns in encrypted vs plaintext sections\n");
    printf("3. Use entropy visualization to identify encrypted regions\n");
    printf("4. Search for method identifiers (XOR, CAESAR, etc.)\n");
    printf("5. Analyze the binary structure of different cipher outputs\n\n");

    printf("Files created for analysis:\n");
    printf("- %s (multi-method encrypted file)\n", crypto_filename);

    return 0;
}