# Network Client - HTTP Binary Protocol Analysis

A comprehensive example demonstrating HTTP networking, binary protocol analysis, and ImHex's network proxy capabilities.

## Overview

This network client example teaches:
- **HTTP/1.1 Protocol Implementation**: Raw socket programming
- **Binary Network Analysis**: Protocol structure examination
- **ImHex Proxy Integration**: Live traffic capture and analysis
- **Network Security Concepts**: Vulnerability identification

## Program Features

### HTTP Client Implementation
```c
// Creates TCP socket connection
int sockfd = create_socket("httpbin.org", 80);

// Sends HTTP/1.1 request with custom headers
send_http_request(sockfd, hostname, "/get");

// Receives and parses HTTP response
receive_http_response(sockfd);
```

### Network Analysis Capabilities
- **Protocol Dissection**: HTTP headers and body separation
- **Binary Data Inspection**: Raw network packet analysis  
- **Performance Metrics**: Bytes sent/received tracking
- **Error Handling**: Network failure detection and reporting

## Key Learning Concepts

### 1. **Network Programming**
- **Socket Creation**: `socket(AF_INET, SOCK_STREAM, 0)`
- **DNS Resolution**: `gethostbyname()` for hostname lookup
- **TCP Connection**: `connect()` to establish link
- **Data Transfer**: `write()`/`read()` for HTTP communication

### 2. **HTTP Protocol Structure**
```http
GET /get HTTP/1.1\r\n
Host: httpbin.org\r\n
User-Agent: ClearlyNetworkClient/1.0\r\n
Accept: text/html,application/xhtml+xml\r\n
Connection: close\r\n
\r\n
```

### 3. **Binary Analysis Opportunities**
- **String Storage**: HTTP headers embedded in binary
- **Network Function Calls**: Socket API usage patterns
- **Buffer Management**: Network I/O buffer analysis
- **Protocol State Machine**: Connection lifecycle tracking

## Build and Usage

### Basic Operations
```bash
# Build the client
make

# Run HTTP request to httpbin.org
make run

# Custom request parameters  
make run-custom

# Complete binary analysis
make analyze
```

### Network Analysis
```bash
# Network-specific analysis
make network-analysis

# Trace system calls
make trace-syscalls

# Compare with curl
make compare-with-curl

# Security vulnerability check
make security
```

## ImHex Integration

### 1. **Binary Structure Analysis**
```bash
# Open client binary in ImHex
make imhex
```

**Look for in ImHex:**
- HTTP request string literals
- Network function symbols
- Socket structure definitions
- Error message strings

### 2. **Live Network Traffic Capture**
```bash
# Interactive proxy demonstration
make proxy-demo
```

**ImHex Proxy Setup:**
1. **Enable Proxy**: Tools → Network Proxy → Enable on port 8080
2. **Route Traffic**: Set `HTTP_PROXY=http://localhost:8080` 
3. **Generate Requests**: Run client or use curl
4. **Analyze Traffic**: View captured HTTP in hex format

### 3. **Network Protocol Patterns**
ImHex can parse HTTP traffic with custom patterns:
```cpp
struct HTTPHeader {
    char method[8];      // GET, POST, etc.
    char path[256];      // Request path
    char version[16];    // HTTP/1.1
    char host[256];      // Host header
    // ... additional headers
};
```

## Advanced Analysis Techniques

### 1. **Packet Capture Integration**
```bash
# Capture traffic while running (requires root)
sudo make capture-traffic

# Analyze with Wireshark
wireshark network_capture.pcap
```

### 2. **Protocol Reverse Engineering**
- **Header Analysis**: Examine HTTP header structure in hex
- **Binary Encoding**: See how text protocols appear in binary
- **State Analysis**: Track connection establishment/teardown
- **Security Assessment**: Identify unencrypted data transmission

### 3. **Performance Analysis**
```bash
# Benchmark network performance
make benchmark

# Start local test server
make test-server
# Then: ./client localhost /test 8000
```

## Binary Analysis Results

### Network Function Symbols
The binary contains references to:
- `socket` - Socket creation
- `connect` - Connection establishment  
- `gethostbyname` - DNS resolution
- `write`/`read` - Data transmission
- `close` - Connection cleanup

### HTTP Protocol Strings
Embedded strings include:
- `"GET %s HTTP/1.1\r\n"` - Request format
- `"User-Agent: ClearlyNetworkClient/1.0"` - Client identification
- `"Connection: close"` - Connection management
- Error messages for network failures

### Security Considerations
- **Buffer Sizes**: 4KB buffer for network I/O
- **Input Validation**: Limited hostname/path validation
- **Encryption**: Uses unencrypted HTTP (not HTTPS)
- **Vulnerabilities**: Potential buffer overflows in network input

## Educational Progression

### From Hello World to Network Client
1. **Complexity Increase**: From simple output to network communication
2. **System Integration**: Socket API and network stack usage
3. **Protocol Implementation**: HTTP/1.1 standard compliance
4. **Error Handling**: Network failure scenarios

### Network Security Insights
- **Traffic Visibility**: All data transmitted in plaintext
- **Man-in-the-Middle**: Susceptible to interception
- **Protocol Analysis**: Headers reveal client capabilities
- **Fingerprinting**: User-Agent string identifies client

## Next Steps

After mastering this example:
1. **Implement HTTPS**: Add SSL/TLS encryption
2. **Add POST Support**: Handle form data submission
3. **Cookie Management**: Implement session handling
4. **Proxy Support**: Add HTTP proxy capability
5. **Move to File I/O**: Next example focuses on binary file formats

## ImHex Proxy Demo Walkthrough

### Step-by-Step Traffic Analysis
1. **Start ImHex** and enable network proxy
2. **Configure Environment**: `export HTTP_PROXY=http://localhost:8080`
3. **Generate Traffic**: Run the client or use curl
4. **Examine Capture**: View HTTP headers in hex format
5. **Pattern Analysis**: Apply HTTP parsing patterns
6. **Security Assessment**: Identify transmitted data

This example bridges the gap between simple programming and real-world network protocols, showing how binary analysis applies to network security and reverse engineering.