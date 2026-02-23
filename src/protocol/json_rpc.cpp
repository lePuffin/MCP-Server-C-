/**
 * @file: json_rpc.cpp
 * @author: lePuffin
 * @date: 2026-02-13
 */

/****** Includes ******/
#include "json_rpc.hpp"
#include <iostream>
#include <stdexcept>
#include <string>

/****** Namespace ******/
namespace thecpuffin {

/****** Defines ******/

/****** Functions ******/
// Public

McpRequest JsonRpc::ParseRequest(const nlohmann::json& message) {
    if (!message.contains("method")) {
        throw std::runtime_error("Invalid JSON-RPC request: missing method");
    }

    McpRequest request(message.value("id", 0), message.at("method").get<std::string>(),
                       message.value("params", nlohmann::json::object()));

    std::cout << "Parsed JSON-RPC request: id=" << request.Id() << ", method=" << request.Method()
              << ", params=" << request.Params() << std::endl;

    return request;
}

// Private

}  // namespace thecpuffin

// End of file
