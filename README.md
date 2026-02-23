# Repo4 – Minimal MCP Server in C++

A minimal Model Context Protocol (MCP) server implemented in modern C++.

This project demonstrates how AI-native infrastructure components can be built
using clean architecture, protocol-driven design, and extensible capability systems.

## Overview

This MCP server communicates via STDIN / STDOUT and processes JSON-RPC-like requests.

The server:

- Reads structured requests from standard input
- Dispatches requests to registered capabilities
- Returns normalized JSON responses

## Architecture

Core concepts:

- **Protocol Layer** – Request / Response modeling
- **Capability System** – Extensible execution units
- **Registry Pattern** – Method dispatching
- **STDIO Transport** – AI-agent friendly communication

## Example Request

```json
{"id":1,"method":"echo","params":"hello world"}
{"id":1,"success":true,"result":"hello world"}
```

## Why This Matters

Modern AI systems rely on external capability providers rather than monolithic logic.

MCP servers act as:

Context providers

Tool execution gateways

System integration layers

This repo focuses purely on infrastructure design, not machine learning.

## Build

Requires:

C++17+

CMake