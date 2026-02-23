/**
 * @file: mcp_request.hpp
 * @brief Declares the McpRequest protocol object.
 *
 * This file defines the McpRequest class, which represents an incoming
 * MCP (Model Context Protocol) request parsed from a JSON-RPC message.
 *
 * @ingroup Protocol
 *
 * McpRequest encapsulates the essential request components required
 * for capability dispatch and execution.
 *
 * @author: lePuffin
 * @copyright: Copyright (c) 2026 Carlos Estevao
 * @date: 2026-02-13
 */

#ifndef _mcp_request_hpp_
#define _mcp_request_hpp_

/****** Includes ******/
#include <cstdint>
#include <string>
#include <utility>

#include <nlohmann/json.hpp>

/****** Namespace ******/
namespace thecpuffin {

/****** Defines ******/

/****** Classes ******/

/**
 * @class McpRequest
 * @brief Represents a parsed MCP request.
 *
 * McpRequest is a lightweight value object containing the fields
 * extracted from a JSON-RPC request message:
 *
 * - Request identifier
 * - Target method / capability name
 * - Parameter payload
 *
 * Instances of McpRequest are typically created by protocol parsing
 * utilities such as JsonRpc.
 */
class McpRequest {
 private:
    uint8_t        id_;      ///< Unique request identifier
    std::string    method_;  ///< Target method or capability name
    nlohmann::json params_;  ///< Parameter payload as a JSON object

 public:
    /**
     * @brief Constructs a new MCP request.
     *
     * @param id Request identifier.
     * @param method Target method or capability name.
     * @param params JSON parameter object.
     */
    McpRequest(uint8_t id, std::string method, const nlohmann::json params)
        : id_(id), method_(std::move(method)), params_(params) {}

    /**
     * @brief Default destructor.
     */
    ~McpRequest() = default;

    /**
     * @brief Parses a raw input string into an McpRequest.
     *
     * Interprets the provided string as a JSON-RPC message and extracts
     * the relevant request fields.
     *
     * @param input Raw JSON input string.
     * @return Parsed McpRequest instance.
     *
     * @throws std::exception If parsing fails or the message is invalid.
     */
    static McpRequest Parse(const std::string& input);

    /**
     * @brief Returns the request identifier.
     *
     * @return Request id.
     */
    uint8_t Id() const { return id_; }

    /**
     * @brief Returns the target method or capability name.
     *
     * @return Method name.
     */
    std::string Method() const { return method_; }

    /**
     * @brief Returns the request parameters.
     *
     * @return JSON parameter object.
     */
    nlohmann::json Params() const { return params_; }
};

};  // namespace thecpuffin

#endif  // _mcp_request_hpp_

// End of file
