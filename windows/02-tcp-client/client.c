#include<stdio.h>
#include<string.h>
#include<winsock2.h>
#include<ws2tcpip.h>

int main() {

    WSADATA wsaData;

    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);

    if (result != 0) {
        printf("Wnosock initialization failed: %d\n", result);

        return 1;
    }

    printf("Winsock initialized successfully.\n");

    SOCKET client_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (client_fd == INVALID_SOCKET) {
        printf("Socket init failed: %d\n", WSAGetLastError());

        WSACleanup();

        return 1;
    }

    printf("Client socket initialized successfully.\n");
    printf("Client socket handle; %llu\n", (unsigned long long)client_fd);

    // We now initialize the structure that describes the remote endpoint the client wants to connect to.
    struct sockaddr_in destination_address = {0};

    destination_address.sin_family = AF_INET;
    destination_address.sin_port = htons(8080);

    int ip_result = inet_pton(
        AF_INET,
        "127.0.0.1",
        &destination_address.sin_addr
    );

    if (ip_result != 1) {
        printf("Ip addresss conversion failed: %d\n", ip_result);

        closesocket(client_fd);
        WSACleanup();

        return 1;
    }

    printf("Ip configured successfully.\n");

    int connect_result = connect(
        client_fd,
        (struct sockaddr *)&destination_address,
        sizeof(destination_address)
    );

    if (connect_result == SOCKET_ERROR) {
        printf("Clent connection failed: %d\n", WSAGetLastError());

        closesocket(client_fd);
        WSACleanup();

        return 1;
    }

    printf("The client successfully connected.\n");

    send(client_fd, "Hello Server", 12, 0);

    if (closesocket(client_fd) == SOCKET_ERROR) {
        printf("Socket closing failed: %d\n", WSAGetLastError());

        WSACleanup();

        return 1;
    }

    WSACleanup();

    printf("The Winshock cleanup successfully");

    return 0;
}