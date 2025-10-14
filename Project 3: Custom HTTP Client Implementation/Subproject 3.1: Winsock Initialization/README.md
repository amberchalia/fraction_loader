Markdown
Code
# Sub-Project 2: Winsock TCP Connect Demo

A minimal, self-contained example that shows how to initialize Winsock, resolve a hostname, open a TCP socket, and complete a three-way handshake to a remote host (google.com:80) on Windows.

---

## 🧪 What it does (high-level)

1. Starts the Winsock 2.2 DLL (`WSAStartup`)  
2. Creates an **unconnected** TCP socket (`socket`)  
3. Translates “google.com” into an IPv4 address (`gethostbyname`)  
4. Fills a `sockaddr_in` structure with the resulting IP + port 80  
5. Performs the TCP three-way handshake (`connect`)  
6. Prints success / failure and releases every resource (`closesocket`, `WSACleanup`)

| Function / Struct | Purpose                                    | Microsoft Docs                                                                                 |
| ----------------- | ------------------------------------------ | ---------------------------------------------------------------------------------------------- |
| `WSADATA`         | Version info returned by `WSAStartup`      | [link](https://learn.microsoft.com/en-us/windows/win32/api/winsock/ns-winsock-wsadata)         |
| `WSAStartup`      | Load & init Winsock DLL                    | [link](https://learn.microsoft.com/en-us/windows/win32/api/winsock/nf-winsock-wsastartup)      |
| `socket`          | Create an endpoint for communication       | [link](https://learn.microsoft.com/en-us/windows/win32/api/winsock2/nf-winsock2-socket)        |
| `hostent`         | Holds resolved host data (IPv4)            | [link](https://learn.microsoft.com/en-us/windows/win32/api/winsock/ns-winsock-hostent)         |
| `gethostbyname`   | DNS lookup (legacy, IPv4 only)             | [link](https://learn.microsoft.com/en-us/windows/win32/api/wsipv6ok/nf-wsipv6ok-gethostbyname) |
| `sockaddr_in`     | IPv4 address + port structure              | [link](https://learn.microsoft.com/en-us/windows/win32/api/ws2def/ns-ws2def-sockaddr_in)       |
| `htons`           | Convert 16-bit value to network byte order | [link](https://learn.microsoft.com/en-us/windows/win32/api/winsock/nf-winsock-htons)           |
| `connect`         | Initiate TCP three-way handshake           | [link](https://learn.microsoft.com/en-us/windows/win32/api/winsock2/nf-winsock2-connect)       |

