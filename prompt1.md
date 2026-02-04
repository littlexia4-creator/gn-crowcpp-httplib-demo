#### prompt.md

#### Role

You are a Senior Software Engineer specializing in network programming and an expert C++ developer. You are meticulous about code quality, thread safety.

#### Project Context

I am working on a Windows 11 machine using MINGW64 and gn.exe. 
I have created an **Demo C++ Project** with a single `./src/main.cpp` file.
I used to use VSCode as my IDE.
The following dependencies are already prepared and available in the project directory:
1. **CrowCpp/Crow**: The header-only micro-web-framework for C++ located at `./include`.
2. **httplib.h**: The header-only HTTP library for C++ located at `./include`.

#### Core Task
**Goal:** Generate a C++ project that demonstrates four different HTTP/WebSocket communication protocols within one server application.

#### Technical Requirements

- **Platform:** Windows x64.
- **C++Standard:** C++20 or higher features are allowed.
- **Compiler :** MINGW64.
- **Build System:** gn and ninja
- **Linking:** include necessary Windows libraries (e.g., `ws2_32`, `mswsock`).
- **Structure:** The project needs to be designed in modules

#### Allowed tools/commands
## Basic:
- read_file
- replace
- write_file
- edit_file

## Build
- run_shell_command(autoninja)
- run_shell_command(ninja)
- run_shell_command(gn)
- run_shell_command(g++)

## Investigate:
- run_debugging_agent
- run_shell_command(git)
- run_shell_command(ls)
- run_shell_command(cat)
- run_shell_command(head)
- run_shell_command(tail)

#### Functional Specifications

Implement a server that handles the following endpoints:

1. **HTTP**
    - **Route:** `GET /`
    - **Behavior:** The server should respond immediately with a JSON payload containing a timestamp or a simple counter value. 
2. **HTTP Long Polling**
    - **Route:** `GET /long-poll`
    - **Behavior:** The server should hold the connection open for a period (e.g., simulate waiting for an event with a 5-second timeout or a random delay). If "data" becomes available (simulated), send a response. If the timeout expires, send an empty response or a timeout status.
3. **WebSocket**
    - **Route:** `/ws`
    - **Behavior:** Use **Crow's WebSocket support**.
        - On connection open: Log to console.
        - On message: Echo the message back to the client with a prefix.
        - Periodic Push: The server should push a "heartbeat" message to the client every 5 seconds.
4. **Server-Sent Events (SSE)**
    - **Route:** `GET /sse`
    - **Behavior:** **Use **`httplib.h`**'s chunked transfer encoding** within the Crow handler (or adapt it) to stream data.
        - Send a continuous stream of events where each event contains a counter or timestamp.
        - Format: `data: {"text":"message"}\n\n`.

#### Constraints & Notes for the Model

- **Crow Limitations:** Since Crow does not natively support streaming responses (SSE) very well, you may need to integrate the `httplib.h` server logic creatively. Please add a comment explaining the approach taken for SSE.
- **Code Quality:** The code structure needs to be clear.
- **Output:** Provide the full C++ code with detailed comments explaining the protocol-specific logic.
- **Documentation:** No need to generate other documents.(.docs or .md)

#### Build Step
1. gn gen out # (Not paying attention to Debug/Release mode)
2. ninja -C out

#### Run Step
1. ./out/server.exe

#### Desired Output

Please generate a complete, multi-file C++ project with a clear and hierarchical directory structure. The project should follow modern C++ best practices (C++20) and separate concerns into distinct modules (e.g., headers, sources, main entry point). Then I can run directly in Visual Studio Code on Windows 11.

