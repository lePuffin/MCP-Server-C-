/**
 * @file main.cpp
 * @brief Entry point for the application.
 * @author lePuffin
 * @copyright Copyright (c) 2026 Carlos Estevao
 * @date 2026-01-31
 */

/****** Includes ******/
#include <iostream>
#include <string>

#include <nlohmann/json.hpp>

#include "capabilities/add_capability.hpp"
#include "capabilities/echo_capability.hpp"
#include "capabilities/reverse_capability.hpp"
#include "core/capability_registry.hpp"
#include "protocol/json_rpc.hpp"
#include "protocol/protocol_handler.hpp"

/****** Defines ******/
static constexpr const char* TAG = "[Main]";

/****** Functions ******/
// Public

int main() {
    // Initialization phase: Print a message and create the TaskManager.
    std::cout << "Initializing application..." << std::endl;

    // Create the capability registry responsible for routing tool calls.
    thecpuffin::CapabilityRegistry registry;

    // Register all supported capabilities.
    // Ownership is transferred to the registry via std::unique_ptr.
    registry.Register(std::make_unique<thecpuffin::EchoCapability>());
    registry.Register(std::make_unique<thecpuffin::ReverseCapability>());
    registry.Register(std::make_unique<thecpuffin::AddCapability>());

    // The server operates in a simple stdin/stdout request-response mode.
    // Each line is expected to contain a complete JSON-RPC message.
    std::string line;
    while (std::getline(std::cin, line)) {
        try {
            // Parse raw input into a JSON object.
            // Any malformed JSON will trigger an exception.
            nlohmann::json message = nlohmann::json::parse(line.data());

            // Convert JSON-RPC payload into a strongly-typed MCP request.
            thecpuffin::McpRequest  request = thecpuffin::JsonRpc::ParseRequest(message);
            thecpuffin::McpResponse response;

            // Dispatch based on the JSON-RPC method field.
            // Protocol-level methods are handled separately from capabilities.
            if (request.Method() == "initialize") {
                // Handle protocol lifecycle negotiation.
                thecpuffin::ProtocolHandler handler;
                response = handler.HandleInitialize(request);

            } else if (request.Method() == "tools/list") {
                // Return metadata about available capabilities/tools.
                response = registry.ListTools(request);

            } else if (request.Method() == "tools/call") {
                // Route request to the appropriate registered capability.
                response = registry.Dispatch(request);

            } else {
                // Unknown method: JSON-RPC compliant error response.
                response = thecpuffin::McpResponse::Error(request.Id(),
                                                          thecpuffin::JsonRpcError::kMethodNotFound,
                                                          "Looked for method: " + request.Method());
            }

            std::cout << response.ToJson() << std::endl;
        } catch (const nlohmann::json::exception& ex) {
            // Covers malformed JSON or schema/type violations.
            nlohmann::json error = {
                {"jsonrpc", "2.0"},
                {"error",
                 {
                     {"code", thecpuffin::JsonRpcError::kParseError},
                     {"message", ex.what()},
                 }},
                {"id", nullptr},
            };

            std::cout << error.dump() << std::endl;
        } catch (const std::exception& ex) {
            // Safety net for logic errors, runtime failures, etc.
            nlohmann::json error = {
                {"jsonrpc", "2.0"},
                {"error",
                 {
                     {"code", thecpuffin::JsonRpcError::kInternalError},
                     {"message", ex.what()},
                 }},
                {"id", nullptr},
            };

            std::cout << error.dump() << std::endl;
        }
    }

    // Cleanup phase: Print a message before exiting.
    std::cout << TAG << " Cleaning up and exiting..." << std::endl;

    return EXIT_SUCCESS;
}

// End of file
