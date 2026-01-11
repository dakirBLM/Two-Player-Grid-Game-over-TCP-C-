# Turn-Based C++ Socket Game (TCP)

A lightweight two-player grid game over TCP sockets. The server coordinates turns and broadcasts the board; clients send `row:col` moves. Built with POSIX sockets, `poll`, threads, and named semaphores.

![C++](https://img.shields.io/badge/C%2B%2B-11%2B-blue) ![Sockets](https://img.shields.io/badge/Network-TCP-green) ![Platform](https://img.shields.io/badge/Platform-macOS-lightgrey)

## Overview
- **Server**: Accepts connections, manages turns with semaphores, broadcasts a 6×6 board after each move.
- **Client**: Connects to server, displays updates, sends moves as `line:column` (1-based).
- **Board**: `.` empty, `O` for Player 1, `X` for Player 2.
- **Commands**: Server accepts `quit` from stdin; client accepts `close` to end.

## Repo Structure
- Top-level examples:
  - [socket_srv.cpp](socket_srv.cpp) — server
  - [socket_cl.cpp](socket_cl.cpp) — client
- Multiple practice folders with Makefiles and variants (e.g. [f/socket_srv.cpp](f/socket_srv.cpp), [f/socket_cl.cpp](f/socket_cl.cpp)).

## Build & Run

### Option 1: Using a folder Makefile (recommended)
```
cd f
make
# Start server (choose a port)
./socket_srv 12345
# In another terminal, start clients
./socket_cl 127.0.0.1 12345
./socket_cl 127.0.0.1 12345
```

### Option 2: Compile top-level files directly
```
# From repo root
g++ -std=c++11 -pthread -o socket_srv socket_srv.cpp
g++ -std=c++11 -o socket_cl socket_cl.cpp
./socket_srv 12345
./socket_cl 127.0.0.1 12345
```

Notes:
- On macOS, named semaphores require `sem_open`; linking with `-pthread` is recommended.
- The server is designed for **two active players**; additional connections may be accepted but not scheduled to play.

## Gameplay
- Server prints `Your turn` to the active client.
- Client sends a move as `line:column` (e.g., `3:4\n`).
- Server validates and updates the board, broadcasts 6 lines + a blank line.
- Invalid moves receive `Invalid move! Cell already occupied.` and the same player retries.

## Protocol
- Text-based over TCP.
- Move format: `N:M` with 1-based indices within 1–6.
- Broadcast format: six lines of board state, followed by an empty line.

## Development Notes
- Key files: [f/socket_srv.cpp](f/socket_srv.cpp), [f/socket_cl.cpp](f/socket_cl.cpp).
- Uses `poll` for multiplexing and `pthread` + named semaphores for turn control.
- Potential extensions: win detection, input sanitization, dynamic board size, CI, containerization.

## Quick Description & Title (for GitHub)
- **Title**: Turn-Based C++ Socket Game
- **Short desc (30 chars)**: Turn-based C++ socket game app

---
Want a root `Makefile` and GitHub Actions workflow added for easy builds and CI? I can scaffold those next.# Two-Player-Grid-Game-over-TCP-C-
