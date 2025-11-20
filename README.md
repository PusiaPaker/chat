# Chat Project

A basic client-server chat application implemented in C++ using sockets and multithreading. This project provides a foundational communication system where multiple clients can connect to a central server to exchange messages in real-time.

## Table of Contents

- [Introduction](#introduction)
- [Features](#features)
- [Installation](#installation)
- [Usage](#usage)
- [Project Structure](#project-structure)
- [Dependencies](#dependencies)
- [Configuration](#configuration)
- [Examples](#examples)
- [Troubleshooting](#troubleshooting)
- [Contributors](#contributors)
- [License](#license)

## Introduction

This chat system is composed of a multi-threaded server and client programs. Clients can send and receive messages simultaneously using separate threads for input and output, and the server broadcasts incoming messages to all connected clients.

## Features

- Multi-threaded server and client
- Real-time messaging
- Message broadcasting to all connected clients
- Graceful handling of disconnections
- Minimal terminal-based UI

## Installation

### Requirements

- C++17 compiler
- CMake >= 3.10
- POSIX-compliant system (e.g., Linux, macOS)

### Build Instructions

```bash
# Clone the repository
git clone <repo-url>
cd <repo-directory>

# Create build directory
mkdir build && cd build

# Generate and build with CMake
cmake ..
make
```

This will produce two binaries: `client` and `server`.

## Usage

### Start the Server

```bash
./server
```

The server will listen for incoming connections on the default port (defined in `server.hpp` or passed via constructor).

### Start the Client

```bash
./client <username>
```

You can optionally provide a name to be displayed with each message. Otherwise, "Client" is used by default.

Clients connect to the server address and port specified in the `Client` constructor.

## Project Structure

```
.
├── CMakeLists.txt
├── include/
│   ├── client.hpp
│   ├── server.hpp
│   └── shared.hpp
└── src/
    ├── client.cpp
    ├── clientChat.cpp
    ├── server.cpp
    ├── serverChat.cpp
    └── shared.cpp
```

- `client.hpp` / `client.cpp` – Handles client socket connection and threading
- `clientChat.cpp` – Entry point for client execution
- `server.hpp` / `server.cpp` – Handles server socket setup, connection handling, and message broadcasting
- `serverChat.cpp` – Entry point for server execution
- `shared.hpp` / `shared.cpp` – Placeholder for shared utilities (e.g., message formatting)

## Dependencies

- POSIX socket libraries (`<sys/socket.h>`, `<netinet/in.h>`, `<arpa/inet.h>`)
- C++ Standard Library (`<iostream>`, `<thread>`, `<vector>`, `<sstream>`)

No third-party dependencies are required.

## Configuration

Port and address configurations are currently hardcoded:
- Server listens on a fixed port (`PORT`) defined in its constructor.
- Clients connect to a predefined address and port.

You may modify the `Client` and `Server` constructors to support configurable parameters.

## Examples

**Terminal 1: Start Server**
```bash
./server
```

**Terminal 2: Start Client**
```bash
./client Alice
```

**Terminal 3: Start Another Client**
```bash
./client Bob
```

Clients can now chat by typing messages into their terminals. The server will relay each message to all connected clients.

## Troubleshooting

- **“socket failed” / “Connection Failed”**: Ensure the server is running and port is not in use.
- **Messages not showing**: Check your terminal supports ANSI escape sequences for cursor control.
- **Port conflicts**: Modify the default port in the source code (`server.cpp` / `client.cpp`).


## License

[MIT License](LICENSE)
