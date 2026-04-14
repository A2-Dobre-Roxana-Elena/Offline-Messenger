<div align="center">
  <h1>Offline Messenger</h1>
  <p>A robust client-server messaging application written in C, featuring concurrent connections, offline message delivery, and conversation history using TCP Sockets and POSIX Threads.</p>
</div>

---

## About the Project

**Offline Messenger** is a network programming project that simulates a real-world messaging service. It implements a client-server architecture using the TCP/IP protocol to ensure reliable message delivery. 

The main highlight of the application is **Offline Messaging**: it differentiates between online and offline users. If a message is sent to a disconnected user, the server securely stores it and delivers it as soon as the user logs back in!

*This project was developed as part of the Computer Networks course at the Faculty of Computer Science, Alexandru Ioan Cuza University of Iași (2021-2022).*

## Key Features

- **User Authentication**: Securely register (`sign-in`) and authenticate (`log-in`) using a username and password.
- **Offline Message Delivery**: Messages sent to offline users are stored and automatically delivered upon their next login.
- **Real-Time Communication**: Instantly exchange text messages with other online users.
- **Conversation History**: Retrieve and view the entire chat history with any specific user.
- **Direct Replies**: Reply directly to a specific message ID in a conversation.
- **Concurrency**: The server handles multiple clients simultaneously using `pthread` (POSIX Threads), ensuring smooth and non-blocking interactions.

## Architecture

- **Protocol**: Reliable data transport using **TCP**.
- **Server (`ser.c`)**: A concurrent server that spawns a new thread for every connected client. It manages global state (users and messages array), handles authentication, and routes messages. 
- **Client (`clie.c`)**: A CLI-based client application. It creates a secondary background thread (`functieRead`) to asynchronously receive and print incoming messages from the server without interrupting the user's typing prompt.

## Getting Started

### Prerequisites

To compile and run this application, you need a C compiler (`gcc`) and a POSIX-compliant environment (Linux, macOS, or WSL on Windows).

### Compilation

Compile the server and the client using GCC, making sure to link the `pthread` library.

```bash
# Compile the server
gcc ser.c -pthread -o server

# Compile the client
gcc clie.c -pthread -o client
```

### Execution

1. **Start the server:**
   ```bash
   ./server
   ```
   *The server will start listening for incoming connections on port `8080`.*

2. **Start a client:**
   Open a new terminal window and run the client executable, providing the server's IP address and the port `8080`.
   ```bash
   # If running locally
   ./client 127.0.0.1 8080
   ```

## Usage Commands

Once the client is running, you will be greeted by the Main Menu. Use the following command syntaxes to interact with the application:

| Action | Command Syntax | Description |
| :--- | :--- | :--- |
| **Sign Up** | `1-<username>-<password>` | Register a new account. |
| **Log In** | `2-<username>-<password>` | Log into an existing account. Receives offline messages. |
| **Send Message** | `3-<recipient>-<message>` | Send a message to another user. |
| **Chat History** | `4-<recipient>` | View the chat history with a specific user. |
| **Reply** | `5-<recipient>-<msg_id>-<reply>` | Reply to a specific message ID. |
| **Log Out** | `6` | Disconnect your current session. |
| **Quit**| `7` | Close the client application. |

*Note: Commands are separated by hyphens (`-`).*

## Author

**Dobre Roxana-Elena** 
- Group 2A2
- Faculty of Computer Science, "Alexandru Ioan Cuza" University, Iași (UAIC)
