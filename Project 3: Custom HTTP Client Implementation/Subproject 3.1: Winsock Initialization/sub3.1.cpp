#include <winsock2.h>
#include <stdio.h>

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsaData;
    SOCKET connectSocket = INVALID_SOCKET;
    struct sockaddr_in serverAddr;
    const char *hostname = "google.com";
    const int port = 80;
    
    // Step 1: Initialize Winsock
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        printf("WSAStartup failed: %d\n", result);
        return 1;
    }
    printf("Winsock initialized successfully\n");
    printf("Version: %d.%d\n", LOBYTE(wsaData.wVersion), HIBYTE(wsaData.wVersion));
    
    // Step 2: Create socket
    connectSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (connectSocket == INVALID_SOCKET) {
        printf("Socket creation failed: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }
    printf("Socket created successfully\n");
    
    // Step 3: Set up server address structure
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    
    // Resolve hostname to IP address
    struct hostent *remoteHost = gethostbyname(hostname);
    if (remoteHost == NULL) {
        printf("Failed to resolve hostname: %s\n", hostname);
        closesocket(connectSocket);
        WSACleanup();
        return 1;
    }
    
    memcpy(&serverAddr.sin_addr, remoteHost->h_addr, remoteHost->h_length);
    printf("Resolved %s to %s\n", hostname, inet_ntoa(serverAddr.sin_addr));
    
    // Step 4: Connect to server
    result = connect(connectSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    if (result == SOCKET_ERROR) {
        printf("Connection failed: %d\n", WSAGetLastError());
        closesocket(connectSocket);
        WSACleanup();
        return 1;
    }
    
    printf("Successfully connected to %s:%d\n", hostname, port);
    
    // Step 5: Cleanup
    closesocket(connectSocket);
    WSACleanup();
    printf("Connection closed and Winsock cleaned up\n");
    
    return 0;
}
