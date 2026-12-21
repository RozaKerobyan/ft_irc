*This project has been created as part of the 42 curriculum by rkerobya, sharteny, anihamba.*

# ft_irc

## Description

**ft_irc** is an IRC (Internet Relay Chat) server implemented in C++98 as part of the 42 curriculum.

The goal of this project is to create an IRC server that allows multiple clients to connect, communicate, and interact through channels using the IRC protocol.

The server handles multiple simultaneous client connections using non-blocking sockets and a single `poll()` system call to monitor communication events.

Clients can connect using an IRC client such as `nc` or any compatible IRC client.

### Main Features

- TCP socket-based server.
- Non-blocking I/O.
- Multiple simultaneous client connections.
- Client registration with nickname, username, and server password.
- Channel creation and management.
- Private messages and channel messages.
- Channel operators and permissions.
- Channel modes and access restrictions.
- IRC numeric replies and error handling.
- Server-side event and error logging.

## Instructions

### Requirements

- C++ compiler supporting C++98.
- Make.
- Unix/Linux environment.
- Netcat (`nc`) for basic testing.

### Compilation

Clone the repository and enter the project directory:

```bash
git clone <repository-url>
cd ft_irc
```

Compile the project:

```bash
make
```

To clean object files:

```bash
make clean
```

To remove object files and the executable:

```bash
make fclean
```

To rebuild the project:

```bash
make re
```

### Execution

Run the server with a port number and a server password:

```bash
./ircserv <port> <password>
```

Example:

```bash
./ircserv 6667 mypassword
```

The server starts listening for incoming client connections on the specified port.

### Connecting to the Server

You can connect using Netcat:

```bash
nc -C 127.0.0.1 6667
```

Replace the IP address and port if you are connecting to a server running on another machine.

### Client Registration

After connecting, register using the following commands:

```irc
PASS mypassword
NICK roza
USER roza 0 * :Roza
```

If registration succeeds, the server responds with:

```irc
:server 001 roza :Welcome to IRC
```

### Basic Usage

Join a channel:

```irc
JOIN #42
```

Send a message to a channel:

```irc
PRIVMSG #42 :Hello everyone!
```

Send a private message:

```irc
PRIVMSG seda :Hello!
```

Set a channel topic:

```irc
TOPIC #42 :Welcome to our channel
```

Display channel members:

```irc
NAMES #42
```

Display available channels:

```irc
LIST
```

Leave a channel:

```irc
PART #42
```

Disconnect from the server:

```irc
QUIT
```

## Supported Commands

The server implements the following IRC commands:

| Command | Description |
|---|---|
| PASS | Authenticate using the server password |
| NICK | Set or change a nickname |
| USER | Set the username and real name |
| JOIN | Join or create a channel |
| PART | Leave a channel |
| QUIT | Disconnect from the server |
| PRIVMSG | Send private or channel messages |
| NAMES | Display channel members |
| LIST | Display available channels |
| TOPIC | View or change a channel topic |
| MODE | View or modify channel modes |
| INVITE | Invite a client to a channel |
| KICK | Remove a client from a channel |

## Supported Channel Modes

| Mode | Description |
|---|---|
| +i / -i | Enable or disable invite-only mode |
| +t / -t | Restrict topic changes to channel operators |
| +k / -k | Set or remove a channel password |
| +o / -o | Give or remove channel operator privileges |
| +l / -l | Set or remove the maximum number of channel members |

## Technical Overview

The project is organized around several main components:

- **Server** — Manages the listening socket, client connections, polling, channels, and message delivery.
- **Client** — Stores individual client information, including file descriptor, nickname, username, and registration state.
- **Channel** — Manages channel members, operators, invitations, topics, and channel modes.
- **Command** — Parses and handles IRC commands.
- **Message** — Processes incoming IRC messages and extracts commands and parameters.

### Network Architecture

The server uses:

- TCP sockets for client-server communication.
- Non-blocking sockets to prevent operations from blocking the server.
- `poll()` to monitor multiple file descriptors.
- Buffered input handling to correctly process partial TCP messages.
- Buffered output handling to manage outgoing messages.

## Resources

### Documentation and References

- **RFC 1459** — Internet Relay Chat Protocol.
- **RFC 2812** — Internet Relay Chat: Client Protocol.
- **C++98 documentation** — Language reference and standard library.
- **Linux manual pages:**
  - `socket(2)`
  - `bind(2)`
  - `listen(2)`
  - `accept(2)`
  - `poll(2)`
  - `fcntl(2)`
  - `recv(2)`
  - `send(2)`

### AI Usage

AI tools were used as learning and development assistants throughout the project.

They were used for:

- Understanding the IRC protocol, its commands, numeric replies, and channel modes.
- Explaining socket programming concepts and non-blocking I/O.
- Analyzing implementation issues and debugging edge cases.
- Reviewing error handling and message-processing logic.
- Designing manual test scenarios for multiple clients, partial TCP messages, channel operations, and connection handling.
- Improving code readability and project documentation.

AI-generated suggestions were reviewed, adapted, and tested by the team. The implementation, integration, and validation of the project were carried out by the team members.

## Team

- **rkerobya**
- **sharteny**
- **anihamba**