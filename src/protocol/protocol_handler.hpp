/**
 * @file: protocol_handler.hpp
 * @brief Declares the ProtocolHandler responsible for protocol-level requests.
 *
 * This file defines the ProtocolHandler class, which implements
 * high-level JSON-RPC/MCP protocol methods that are not delegated
 * to individual capabilities.
 *
 * @ingroup Protocol
 *
 * ProtocolHandler manages core protocol lifecycle operations such as
 * initialization and server metadata negotiation.
 *
 * @author: lePuffin
 * @copyright: Copyright (c) 2026 Carlos Estevao
 * @date: 2026-02-20
 */

#ifndef _protocol_handler_hpp_
#define _protocol_handler_hpp_

/****** Includes ******/
#include <iostream>
#include <string>
#include <utility>

#include <nlohmann/json.hpp>

#include "protocol/mcp_request.hpp"
#include "protocol/mcp_response.hpp"

/****** Namespace ******/
namespace thecpuffin {

/****** Defines ******/

/****** Classes ******/

/**
 * @class ProtocolHandler
 * @brief Handles core MCP protocol lifecycle operations.
 *
 * ProtocolHandler is responsible for processing protocol-level
 * requests such as initialization and capability negotiation.
 *
 * Unlike Capability implementations, this class handles methods
 * that belong to the server protocol itself rather than tool logic.
 */
class ProtocolHandler {
 public:
    /**
     * @brief Default constructor.
     */
    ProtocolHandler() = default;

    /**
     * @brief Default destructor.
     */
    ~ProtocolHandler() = default;

    /**
     * @brief Handles an "initialize" request.
     *
     * Constructs and returns a JSON-RPC compliant response containing:
     * - Protocol version
     * - Server metadata (name and version)
     * - Declared capabilities
     *
     * The method also logs the received parameters and generated
     * response to standard output for debugging purposes.
     *
     * @param request The incoming MCP initialize request.
     * @return McpResponse containing initialization metadata.
     */
    McpResponse HandleInitialize(const McpRequest& request) {
        nlohmann::json result = {
            {"protocolVersion", "2026-01-01"},
            {"serverInfo",
             {
                 {"name", "thecpuffin-mcp-server"},
                 {"version", "1.0.0"},
             }},
            {"capabilities",
             {
                 {"tools", nlohmann::json::object()},
             }},
        };

        std::cout << "Handled initialize request with params: " << request.Params().dump(4)
                  << std::endl;
        std::cout << "Responding with: " << result.dump() << std::endl;

        return McpResponse::Ok(request.Id(), result);
    }
};

};  // namespace thecpuffin

#endif  // _protocol_handler_hpp_

// End of file
