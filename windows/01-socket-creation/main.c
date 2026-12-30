#include<stdio.h>
#include<winsock2.h>
#include<ws2tcpip.h>

int main() {

    // 1. Initialize Winsock
    WSADATA wsaData;

    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);

    if (result != 0) {
        printf("WSAStartup Failed: %d\n", result);
        return 1;
    }

    printf("Winsock initilalized successfully.\n");

    // 2. Create a TCP IPv4 socket
    // The OS return as socket handel
    SOCKET server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (server_fd == INVALID_SOCKET) {

        // printf("Invalid socket or socket creation failed\n");
        // return -1;

        printf("Socket creation failed: %d\n", WSAGetLastError());

        WSACleanup();

        return 1;
    }

    printf("Socket created succesfully.\n");
    printf("Socket handle; %llu\n", (unsigned long long)server_fd);

    // 3. Close socket
    if (closesocket(server_fd) == SOCKET_ERROR) {
        printf("Socket close failed: %d\n", WSAGetLastError());

        WSACleanup();
        return 1;
    }
    
    printf("Socket Closed successfully.\n");

    // 4. Cleanup Winsock
    WSACleanup();

    printf("Winsock cleanup complete.\n");

    return 0;
}
