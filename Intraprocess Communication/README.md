# Intraprocess Communication using TCP Sockets

## Overview
This project demonstrates **intraprocess communication** using **TCP sockets in C**. It consists of a simple client-server architecture where the server listens for incoming connections and processes messages sent by the client. The project also includes basic multithreading (via `pthread`) and optional linked list handling (from `list.c`) for message management.

---

## Files
- **serv.c** — The server program that creates a TCP socket, binds to a port, listens for client connections, and receives messages.
- **cli.c** — The client program that connects to the server and sends user-inputted messages.
- **list.c / list.h** *(optional)* — A supporting module for managing message lists or queues.
- **README.md** — Project documentation.

---

## Features
- Uses **TCP sockets** for reliable communication.
- Demonstrates **multithreading** for concurrent handling of client requests.
- Implements **intraprocess communication** (server-client on the same machine).
- Handles **basic error checking** and **graceful termination**.

---

## Compilation
Use the following commands to compile both programs:

```bash
# Compile the server
gcc serv.c list.c -lpthread -Wall -o server

# Compile the client
gcc cli.c -lpthread -Wall -o client
