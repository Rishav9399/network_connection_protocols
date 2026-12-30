# TCP Socket Programming

> A practical, step-by-step journey through TCP socket programming on Windows using C and the Winsock API.

<div align="center">

**Platform:** Windows &nbsp;|&nbsp; **Language:** C &nbsp;|&nbsp; **API:** Winsock 2

</div>

## Overview

This repository demonstrates the foundational steps required to create a TCP server socket on Windows. The current implementation initializes Winsock, creates an IPv4 TCP stream socket, converts a loopback IP address, binds the socket to port `8080`, starts listening, closes the socket, and cleans up Winsock.

Each lesson is kept small and focused so that the purpose of every Winsock call is easy to understand.

## Implemented Examples

| Lesson | Description | Status |
| :--- | :--- | :---: |
| `01-socket-creation` | Initialize Winsock, configure, bind, listen on a TCP/IPv4 socket, and clean up | ✅ |

## Project Structure

```text
tcp-socket-programming/
├── README.md
└── windows/
    └── 01-socket-creation/
        ├── main.c
        └── socket.exe
```

## Windows API Flow

The first example follows this lifecycle:

```text
WSAStartup()
    ↓
socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)
    ↓
inet_pton(AF_INET, "127.0.0.1", ...)
    ↓
bind(..., 127.0.0.1:8080)
    ↓
listen(..., SOMAXCONN)
    ↓
closesocket()
    ↓
WSACleanup()
```

## Prerequisites

- Windows 10 or later
- MSYS2 installed with the UCRT64 toolchain
- GCC and the Winsock development libraries

From the **MSYS2 UCRT64** terminal, install the compiler package if it is not already available:

```bash
pacman -Syu
pacman -S --needed mingw-w64-ucrt-x86_64-gcc
```

## Build and Run

Open a terminal and enter the example directory.

### MSYS2 UCRT64 / GCC

```bash
cd windows/01-socket-creation

gcc main.c -o socket.exe -lws2_32
./socket.exe
```

In this repository, the detected compiler is installed at:

```text
C:\msys64\ucrt64\bin\gcc.exe
```

## Expected Output

```text
Winsock initilalized successfully.
Socket created succesfully.
Socket handle; <socket handle>
Server address configured successfully.
Socket successfully bount to 127.0.0.1:8080
Server is listening on 127.0.0.1:8080
Socket Closed successfully.
Winsock cleanup complete.
```

The socket handle value will differ each time the program runs.

## What This Example Demonstrates

### 1. Winsock Initialization

`WSAStartup(MAKEWORD(2, 2), &wsaData)` loads and initializes the Winsock 2 library.

### 2. Socket Creation

```c
SOCKET server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
```

- `AF_INET` uses IPv4 addressing.
- `SOCK_STREAM` requests a TCP-style byte stream.
- `IPPROTO_TCP` explicitly selects the TCP protocol.

### 3. Address Configuration

The server address is configured with `sockaddr_in`:

- IPv4 address family: `AF_INET`
- Loopback address: `127.0.0.1`
- Port: `8080`

`inet_pton()` converts the human-readable IP address into binary network format.

### 4. Binding the Socket

`bind()` associates the socket with `127.0.0.1:8080`. A `SOCKET_ERROR` result indicates that the address could not be assigned.

### 5. Listening for Connections

`listen(server_fd, SOMAXCONN)` puts the socket into passive listening mode and allows it to accept a large pending connection backlog.

### 6. Socket Closure

`closesocket(server_fd)` releases the operating-system socket handle.

### 7. Winsock Cleanup

`WSACleanup()` releases resources associated with Winsock.

## Error Handling

The program checks every critical Winsock operation:

- `WSAStartup` reports a startup failure.
- `socket` reports an invalid socket handle through `INVALID_SOCKET`.
- `inet_pton` verifies that the IPv4 address was converted successfully.
- `bind` reports an address or port binding failure.
- `listen` reports a failure to enter listening mode.
- `closesocket` reports failures through `SOCKET_ERROR`.
- `WSAGetLastError()` provides the relevant Windows error code.

## Future Learning Path

- Accept incoming client connections
- Send and receive data
- Build a simple TCP echo server
- Add a TCP client
- Improve concurrent connection handling

## Learning Goals

- Understand the Windows socket lifecycle
- Learn the purpose of core Winsock functions
- Practice IPv4 TCP socket setup in C
- Prepare the foundation for client-server communication

## License

This project is intended for learning and educational use.