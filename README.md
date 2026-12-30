# TCP Socket Programming

> A practical, step-by-step journey through TCP socket programming on Windows using C and the Winsock API.

<div align="center">

**Platform:** Windows &nbsp;|&nbsp; **Language:** C &nbsp;|&nbsp; **API:** Winsock 2

</div>

## Overview

This repository demonstrates the foundational steps required to create and manage a TCP socket on Windows. The current implementation initializes the Winsock library, creates an IPv4 TCP stream socket, closes the socket, and performs Winsock cleanup.

Each lesson is kept small and focused so that the purpose of every Winsock call is easy to understand.

## Implemented Examples

| Lesson | Description | Status |
| :--- | :--- | :---: |
| `01-socket-creation` | Initialize Winsock, create a TCP/IPv4 socket, and close it safely | ✅ |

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
closesocket()
    ↓
WSACleanup()
```

## Prerequisites

- Windows 10 or later
- MSYS2 with the UCRT64 toolchain
- GCC installed in the UCRT64 environment

## Build and Run

Open a terminal and enter the example directory.

### MSYS2 UCRT64 / GCC

```powershell
cd windows\01-socket-creation

gcc main.c -o socket.exe -lws2_32
.\socket.exe
```

In this repository, the detected compiler is installed at:

```text
C:\msys64\ucrt64\bin\gcc.exe
```

## Expected Output

```text
Winsock initilalized successfully.
Socket created succesfully.
Socket handle: <socket handle>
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

### 3. Socket Closure

`closesocket(server_fd)` releases the operating-system socket handle.

### 4. Winsock Cleanup

`WSACleanup()` releases resources associated with Winsock.

## Error Handling

The program checks every critical Winsock operation:

- `WSAStartup` reports a startup failure.
- `socket` reports an invalid socket handle through `INVALID_SOCKET`.
- `closesocket` reports failures through `SOCKET_ERROR`.
- `WSAGetLastError()` provides the relevant Windows error code.

## Future Learning Path

- Bind a socket to an IP address and port
- Put a socket into listening mode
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