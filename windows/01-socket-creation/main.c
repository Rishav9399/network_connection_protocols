#include<stdio.h>
#include<string.h>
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

    // Initialize the server address structure.
    struct sockaddr_in server_address = {0};

    // Specipy IPv4
    server_address.sin_family = AF_INET;
    // Specify port 8080
    server_address.sin_port = htons(8080);

    // inet_pton() = Internet Presentation to Network.
    // Convert IPv4 string into binary representation
    int ip_result = inet_pton(
        AF_INET,
        "127.0.0.1",
        &server_address.sin_addr
    );

    if (ip_result != 1) {
        printf("IP address conversion failed.\n");

        closesocket(server_fd);
        WSACleanup();

        return 1;
    }

    printf("Server address configured successfully.\n");

    // BIND
    int bind_result = bind(
        server_fd,
        (struct sockaddr *)&server_address,
        sizeof(server_address)
    );

    if (bind_result == SOCKET_ERROR) {
        printf("Bind failed: %d\n", WSAGetLastError());

        closesocket(server_fd);
        WSACleanup();

        return 1;
    }

    printf("Socket successfully bount to 127.0.0.1:8080\n");

    // listening implementation
    int listen_result = listen(server_fd, SOMAXCONN);

    if (listen_result == SOCKET_ERROR) {
        printf("Listen failed: %d\n", WSAGetLastError());

        closesocket(server_fd);
        WSACleanup();

        return 1;
    }

    printf("Server is listening on 127.0.0.1:8080\n");

    // Accept an incoming client connection.
    printf("Waiting for a client connection...\n");

    SOCKET client_fd = accept(server_fd, NULL, NULL);

    if (client_fd == INVALID_SOCKET) {
        printf("Accept Failed: %d\n", WSAGetLastError());

        closesocket(server_fd);
        WSACleanup();

        return 1;
    }

    printf("Client connected successfully.");

    // Implement the recv() for the server to receive message from the client.
    char buffer[13] = {0};

    int total_received = 0;

    while (total_received < 12) {
        int bytes_received = recv(
            client_fd,
            buffer + total_received,
            12 - total_received,
            0
        );

        if (bytes_received <= 0) {
            printf("Conection closed or recived failed.\n");
            break;
        }

        total_received += bytes_received;
    }

    if (total_received == 12) {
        buffer[12] = '\0';

        printf("\nReceived from Master: %s\n", buffer);
    }

    recv(client_fd, buffer, 100, 0);

    // 3. Close socket
    if (closesocket(client_fd) == SOCKET_ERROR) {
        printf("Client socket close failed: %d\n", WSAGetLastError());

        WSACleanup();

        return 1;
    }

    if (closesocket(server_fd) == SOCKET_ERROR) {
        printf("Socket close failed: %d\n", WSAGetLastError());

        WSACleanup();
        return 1;
    }
    
    printf(" Both Sockets Closed successfully.\n");

    // 4. Cleanup Winsock
    WSACleanup();

    printf("Winsock cleanup complete.\n");

    return 0;
}
