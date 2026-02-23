/**
 * @file: echo_capability.cpp
 * @author: lePuffin
 * @date: 2026-02-13
 */

/****** Includes ******/
#include "echo_capability.hpp"
#include <string>

/****** Namespace ******/
namespace thecpuffin {

/****** Defines ******/

/****** Functions ******/
// Public

std::string EchoCapability::Name() const {
    return "echo";
}

McpResponse EchoCapability::Handle(const McpRequest& request) {
    const auto& params = request.Params();

    if (!params.is_object()) {
        return McpResponse::Error(request.Id(), JsonRpcError::kInvalidParams,
                                  "params must be an object");
    }
    if (!params.contains("message") || !params["message"].is_string()) {
        return McpResponse::Error(request.Id(), JsonRpcError::kInvalidParams,
                                  "Missing or invalid message");
    }
    std::string message = params["message"];

    return McpResponse::Ok(request.Id(), {{"message", message}});
}

std::string EchoCapability::Description() const {
    return "A simple capability that echoes back the input message.";
}

nlohmann::json EchoCapability::InputSchema() const {
    return {
        {"type", "object"},
        {"properties",
         {
             {"message",
              {
                  {"type", "string"},
                  {"description", "The message to be echoed back."},
              }},
         }},
        {"required", {"message"}},
    };
}

// Private

}  // namespace thecpuffin

// End of file
