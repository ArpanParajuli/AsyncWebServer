# AsyncServer (C)

A minimal **asynchronous (non-blocking) TCP/HTTP server** written in **C** using Linux system calls.  
This project is built to understand **how real web servers work internally**, without frameworks or abstractions.

The goal is **learning**, **performance awareness**, and **low-level backend fundamentals**.

---

## 🚀 Features

- Written in **pure C**
- Uses **non-blocking sockets** (`SOCK_NONBLOCK`)
- Linux-based (POSIX APIs)
- Handles basic **HTTP requests**
- Returns a simple **HTTP/1.1 response**
- Designed for **learning async server architecture**
- No external libraries

---

## 🧠 Why this project?

Most modern backend developers use frameworks, but **real performance comes from understanding the OS**.

This server helps you learn:

- How sockets work internally
- How non-blocking I/O behaves
- What happens when `accept()` has no clients
- Why async servers scale better than blocking ones
- The foundation behind servers like **Nginx, Redis, and Node.js**

---

## ⚙️ How it works (High Level)

1. Create a TCP socket using `socket()`
2. Set it to **non-blocking mode**
3. Bind the socket to a port
4. Listen for incoming connections
5. Repeatedly:
   - Accept new clients
   - Read request data
   - Send an HTTP response
   - Close the connection

If no client is available, the server **does not block** — it continues running.

---

## 🧩 Key Concepts Used

- `socket()`
- `bind()`
- `listen()`
- `accept()` (non-blocking)
- `recv()`
- `send()`
- `errno` (`EAGAIN`, `EWOULDBLOCK`)
- `SOCK_NONBLOCK`
- Linux networking (`AF_INET`, `sockaddr_in`)

---

## 🖥️ Build & Run

### Compile
```bash
gcc server.c -o async_server
