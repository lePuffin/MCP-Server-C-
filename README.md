# MCP Server

## Overview
This project implements a lightweight JSON-RPC-based MCP server with a capability system. Capabilities are tools that can be dynamically registered and invoked via JSON-RPC requests.

## Features
- JSON-RPC 2.0 compliant server
- Capability-based architecture
- Built-in capabilities: `EchoCapability`, `ReverseCapability`, `AddCapability`
- Protocol handler for server lifecycle (`initialize` request)
- Capability registry for dispatching tool calls

## Project Structure
```
capabilities/      # Individual capabilities (Echo, Reverse, Add)
core/              # Core components (Capability base class, CapabilityRegistry)
protocol/          # Protocol layer (JSON-RPC parser, MCP Request/Response, ProtocolHandler)
tests/             # Unit tests using CppUTest
main.cpp           # Application entry point
```

## Build & Run
```bash
mkdir build && cd build
cmake ..
make
./McpServerCpp  # Starts the server, reads JSON-RPC messages from stdin
```

## Unit Tests
Unit tests are implemented with CppUTest.
```bash
make test  # or run the compiled test executable
```

## Adding New Capabilities
1. Create a new class inheriting from `thecpuffin::Capability`.
2. Implement the required virtual methods:
   - `Name()`
   - `Description()`
   - `Handle(const McpRequest& request)`
   - `InputSchema()`
3. Register the capability in `CapabilityRegistry` in `main.cpp`.

## License
Copyright (c) 2026 Carlos Estevao
