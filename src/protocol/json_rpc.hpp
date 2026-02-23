/**
 * @file: json_rpc.hpp
 * @brief Declares JSON-RPC parsing utilities.
 *
 * This file defines the JsonRpc helper class responsible for translating
 * raw JSON-RPC messages into internal MCP request objects.
 *
 * @ingroup Protocol
 *
 * JsonRpc acts as a protocol boundary component, converting external
 * wire-format messages into strongly-typed domain structures.
 *
 * @author: lePuffin
 * @copyright: Copyright (c) 2026 Carlos Estevao
 * @date: 2026-02-13
 */

#ifndef _json_rpc_hpp_
#define _json_rpc_hpp_

/****** Includes ******/
#include <string>

#include <nlohmann/json.hpp>

#include "mcp_request.hpp"

/****** Namespace ******/
namespace thecpuffin {

/****** Defines ******/

/****** Classes ******/

/**
 * @class JsonRpc
 * @brief Utility class for JSON-RPC message handling.
 *
 * JsonRpc provides static helpers for interpreting JSON-RPC messages
 * received by the system. Its primary responsibility is converting
 * generic JSON payloads into validated McpRequest instances.
 *
 * This class is intentionally stateless and does not maintain any
 * internal data.
 */
class JsonRpc {
 public:
    /**
     * @brief Default constructor.
     */
    JsonRpc() = default;

    /**
     * @brief Default destructor.
     */
    ~JsonRpc() = default;

    /**
     * @brief Parses a JSON-RPC message into an MCP request.
     *
     * Validates the structure of the provided JSON object and extracts
     * the relevant fields required to construct an McpRequest.
     *
     * @param message The JSON-RPC message to parse.
     * @return A constructed McpRequest object.
     *
     * @throws std::exception If the message is malformed or invalid.
     */
    static McpRequest ParseRequest(const nlohmann::json& message);
};

};  // namespace thecpuffin

#endif  // _json_rpc_hpp_

// End of file
