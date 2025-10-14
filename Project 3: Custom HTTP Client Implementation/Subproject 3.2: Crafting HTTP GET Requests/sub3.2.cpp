#include <winsock2.h>
#include <stdio.h>
#include <string.h>

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsaData;
    SOCKET connectSocket = INVALID_SOCKET;
    struct sockaddr_in serverAddr;
    const char *hostname = "httpbin.org";  // Better for testing HTTP
    const int port = 80;
    char buffer[4096];
    int bytes_received;
    
    // Initialize Winsock
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        printf("WSAStartup failed: %d\n", result);
        return 1;
    }
    
    // Create socket
    connectSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (connectSocket == INVALID_SOCKET) {
        printf("Socket creation failed: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }
    
    // Set up server address
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    
    // Resolve hostname
    struct hostent *remoteHost = gethostbyname(hostname);
    if (remoteHost == NULL) {
        printf("Failed to resolve hostname: %s\n", hostname);
        closesocket(connectSocket);
        WSACleanup();
        return 1;
    }
    
    memcpy(&serverAddr.sin_addr, remoteHost->h_addr, remoteHost->h_length);
    printf("Resolved %s to %s\n", hostname, inet_ntoa(serverAddr.sin_addr));
    
    // Connect to server
    result = connect(connectSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    if (result == SOCKET_ERROR) {
        printf("Connection failed: %d\n", WSAGetLastError());
        closesocket(connectSocket);
        WSACleanup();
        return 1;
    }
    
    printf("Connected to %s:%d\n", hostname, port);
    
    // Send HTTP GET request
    char http_request[1024];
    snprintf(http_request, sizeof(http_request),
        "GET /get HTTP/1.1\r\n"
        "Host: %s\r\n"
        "User-Agent: Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36\r\n"
        "Accept: application/json\r\n"
        "Connection: close\r\n"
        "\r\n",
        hostname);
    
    printf("Sending request:\n%s\n", http_request);
    
    int bytes_sent = send(connectSocket, http_request, strlen(http_request), 0);
    if (bytes_sent == SOCKET_ERROR) {
        printf("send() failed: %d\n", WSAGetLastError());
    } else {
        printf("Successfully sent %d bytes\n\n", bytes_sent);
        
        // Receive response
        printf("Receiving response...\n");
        while ((bytes_received = recv(connectSocket, buffer, sizeof(buffer) - 1, 0)) > 0) {
            buffer[bytes_received] = '\0';  // Null terminate
            printf("%s", buffer);
        }
        
        if (bytes_received == SOCKET_ERROR) {
            printf("recv() failed: %d\n", WSAGetLastError());
        }
    }
    
    // Cleanup
    closesocket(connectSocket);
    WSACleanup();
    return 0;
}
