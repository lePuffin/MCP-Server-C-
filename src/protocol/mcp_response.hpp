/**
 * @file: mcp_response.hpp
 * @brief Declares the McpResponse protocol object and JSON-RPC errors.
 *
 * This file defines the McpResponse class, which represents an outgoing
 * MCP / JSON-RPC response message, along with the JsonRpcError codes.
 *
 * @ingroup Protocol
 *
 * McpResponse encapsulates both successful results and error responses
 * following the JSON-RPC 2.0 specification.
 *
 * @author: lePuffin
 * @copyright: Copyright (c) 2026 Carlos Estevao
 * @date: 2026-02-13
 */

#ifndef _mcp_response_hpp_
#define _mcp_response_hpp_

/****** Includes ******/
#include <cstdint>
#include <sstream>
#include <string>
#include <utility>

#include <nlohmann/json.hpp>

/****** Namespace ******/
namespace thecpuffin {

/****** Defines ******/

/**
 * @enum JsonRpcError
 * @brief Standard JSON-RPC error codes.
 *
 * Enumerates the error codes defined by the JSON-RPC 2.0 specification.
 * These values are used when constructing error responses.
 */
enum class JsonRpcError {
    kParseError     = -32700,  ///< Invalid JSON was received by the server.
    kInvalidRequest = -32600,  ///< The JSON sent is not a valid Request object.
    kMethodNotFound = -32601,  ///< The method does not exist / is not available.
    kInvalidParams  = -32602,  ///< Invalid method parameter(s).
    kInternalError  = -32603   ///< Internal JSON-RPC error.
};

/****** Classes ******/

/**
 * @class McpResponse
 * @brief Represents an MCP / JSON-RPC response message.
 *
 * McpResponse models both successful and error responses returned by
 * capabilities or protocol handlers. Instances are typically created
 * via the static factory helpers Ok() and Error().
 *
 * The response can be serialized into JSON using ToJson().
 */
class McpResponse {
 private:
    uint16_t id_;  ///< Unique request identifier (copied from the corresponding request)
    bool     is_error_ = false;  ///< Flag indicating if this response represents an error

    nlohmann::json result_;  ///< Result payload for successful responses
    nlohmann::json
        error_;  ///< Error object for error responses, containing "code" and "message" fields

 public:
    /**
     * @brief Constructs a default response.
     *
     * Primarily intended for internal use by factory helpers.
     */
    McpResponse() : id_(0), is_error_(false) {}

    /**
     * @brief Default destructor.
     */
    ~McpResponse() = default;

    /**
     * @brief Creates a successful response.
     *
     * @param id Request identifier.
     * @param result JSON result payload.
     * @return Constructed success response.
     */
    static McpResponse Ok(uint16_t id, const nlohmann::json& result) {
        McpResponse response;
        response.id_       = id;
        response.is_error_ = false;
        response.result_   = result;
        return response;
    }

    /**
     * @brief Creates an error response.
     *
     * @param id Request identifier.
     * @param code JSON-RPC error code.
     * @param message Human-readable error description.
     * @return Constructed error response.
     */
    static McpResponse Error(uint16_t id, JsonRpcError code, const std::string& message) {
        McpResponse response;
        response.id_       = id;
        response.is_error_ = true;
        response.error_    = {
            {"code", code},
            {"message", message},
        };
        return response;
    }

    /**
     * @brief Serializes the response to a JSON string.
     *
     * Produces a JSON-RPC 2.0 compliant response object containing either
     * a result or error field.
     *
     * @return JSON representation of the response.
     */
    std::string ToJson() const {
        nlohmann::json json = {
            {"jsonrpc", "2.0"},
            {"id", id_},
        };

        if (is_error_) {
            json["error"] = error_;
        } else {
            json["result"] = result_;
        }

        return json.dump();
    }

    /**
     * @brief Returns the response identifier.
     *
     * @return Response id.
     */
    uint16_t Id() const { return id_; }

    /**
     * @brief Indicates whether the response is an error.
     *
     * @return True if this is an error response.
     */
    bool IsError() const { return is_error_; }

    /**
     * @brief Returns the result payload.
     *
     * Only valid when IsError() is false.
     *
     * @return JSON result object.
     */
    const nlohmann::json& Result() const { return result_; }
};

};  // namespace thecpuffin

#endif  // _mcp_response_hpp_

// End of file
