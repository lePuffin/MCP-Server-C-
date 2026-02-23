/**
 * @file: mcp_request.cpp
 * @author: lePuffin
 * @date: 2026-02-18
 */

/****** Includes ******/
#include "mcp_request.hpp"
#include <stdexcept>
#include <string>

/****** Namespace ******/
namespace thecpuffin {

/****** Defines ******/

/****** Functions ******/
// Public

McpRequest McpRequest::Parse(const std::string& input) {
    // Example
    // {"id":1,"method":"echo","params":"hello"}

    auto id_pos     = input.find("\"id\":");
    auto method_pos = input.find("\"method\":\"");
    auto params_pos = input.find("\"params\":\"");

    if (id_pos == std::string::npos || method_pos == std::string::npos ||
        params_pos == std::string::npos) {
        throw std::runtime_error("Invalid MCP request");
    }

    uint8_t id = static_cast<uint8_t>(std::stoi(input.substr(id_pos + 5)));

    auto        method_start = method_pos + 10;
    auto        method_end   = input.find("\"", method_start);
    std::string method       = input.substr(method_start, method_end - method_start);

    auto        params_start = params_pos + 10;
    auto        params_end   = input.find("\"", params_start);
    std::string params       = input.substr(params_start, params_end - params_start);

    return McpRequest(id, method, params);
}

// Private

}  // namespace thecpuffin

// End of file
