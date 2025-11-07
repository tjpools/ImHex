#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUFFER_SIZE 4096

int create_socket(const char* hostname, int port) {
    struct hostent *server;
    struct sockaddr_in serv_addr;
    int sockfd;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        return -1;
    }

    // Get server info
    server = gethostbyname(hostname);
    if (server == NULL) {
        fprintf(stderr, "ERROR, no such host: %s\n", hostname);
        close(sockfd);
        return -1;
    }

    // Setup server address structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    memcpy(&serv_addr.sin_addr.s_addr, server->h_addr_list[0], server->h_length);
    serv_addr.sin_port = htons(port);

    // Connect to server
    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        close(sockfd);
        return -1;
    }

    return sockfd;
}

int send_http_request(int sockfd, const char* hostname, const char* path) {
    char request[BUFFER_SIZE];
    int bytes_sent;

    // Build HTTP/1.1 request
    snprintf(request, sizeof(request),
        "GET %s HTTP/1.1\r\n"
        "Host: %s\r\n"
        "User-Agent: ClearlyNetworkClient/1.0\r\n"
        "Accept: text/html,application/xhtml+xml,application/xml;q=0.9,*/*;q=0.8\r\n"
        "Accept-Language: en-US,en;q=0.5\r\n"
        "Accept-Encoding: gzip, deflate\r\n"
        "Connection: close\r\n"
        "\r\n",
        path, hostname);

    printf("Sending HTTP request:\n");
    printf("====================\n");
    printf("%s", request);
    printf("====================\n\n");

    // Send the request
    bytes_sent = write(sockfd, request, strlen(request));
    if (bytes_sent < 0) {
        perror("ERROR writing to socket");
        return -1;
    }

    printf("Sent %d bytes\n\n", bytes_sent);
    return bytes_sent;
}

int receive_http_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    int bytes_received;
    int total_bytes = 0;
    int header_complete = 0;

    printf("Receiving HTTP response:\n");
    printf("========================\n");

    while ((bytes_received = read(sockfd, buffer, BUFFER_SIZE - 1)) > 0) {
        buffer[bytes_received] = '\0';
        total_bytes += bytes_received;

        // Print response (first 1024 chars to avoid flooding)
        if (total_bytes <= 1024) {
            printf("%s", buffer);
        } else if (!header_complete) {
            // Look for end of headers
            if (strstr(buffer, "\r\n\r\n") != NULL) {
                header_complete = 1;
                printf("[... response body truncated for display ...]\n");
            } else {
                printf("%s", buffer);
            }
        }
    }

    printf("\n========================\n");
    printf("Total bytes received: %d\n\n", total_bytes);

    if (bytes_received < 0) {
        perror("ERROR reading from socket");
        return -1;
    }

    return total_bytes;
}

void print_binary_analysis_info(const char* hostname, int port) {
    printf("Binary Analysis Information:\n");
    printf("============================\n");
    printf("Target: %s:%d\n", hostname, port);
    printf("Protocol: HTTP/1.1 over TCP\n");
    printf("Socket Family: AF_INET (IPv4)\n");
    printf("Socket Type: SOCK_STREAM (TCP)\n");
    printf("Buffer Size: %d bytes\n", BUFFER_SIZE);
    printf("User-Agent: ClearlyNetworkClient/1.0\n");
    printf("\nFor ImHex Analysis:\n");
    printf("- Enable proxy mode to capture this traffic\n");
    printf("- Look for HTTP headers in hex view\n");
    printf("- Analyze TCP packet structure\n");
    printf("- Examine binary representation of text protocols\n\n");
}

int main(int argc, char *argv[]) {
    const char* hostname = "httpbin.org";  // Safe test endpoint
    const char* path = "/get";
    int port = 80;
    int sockfd;

    printf("C Network Client - Binary Analysis Demo\n");
    printf("======================================\n\n");

    // Parse command line arguments
    if (argc >= 2) {
        hostname = argv[1];
    }
    if (argc >= 3) {
        path = argv[2];
    }
    if (argc >= 4) {
        port = atoi(argv[3]);
    }

    print_binary_analysis_info(hostname, port);

    // Create connection
    printf("Connecting to %s:%d...\n", hostname, port);
    sockfd = create_socket(hostname, port);
    if (sockfd < 0) {
        exit(EXIT_FAILURE);
    }
    printf("Connected successfully!\n\n");

    // Send HTTP request
    if (send_http_request(sockfd, hostname, path) < 0) {
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Receive response
    if (receive_http_response(sockfd) < 0) {
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Clean up
    close(sockfd);
    printf("Connection closed.\n");
    printf("\nNext steps for binary analysis:\n");
    printf("1. Run 'make analyze' to examine the binary\n");
    printf("2. Use 'make imhex' to open in ImHex\n");
    printf("3. Enable ImHex proxy to capture live traffic\n");
    printf("4. Compare network packets with binary structure\n");

    return 0;
}