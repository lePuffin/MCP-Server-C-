/**
 * @file: capability_registry.cpp
 * @author: lePuffin
 * @date: 2026-02-13
 */

/****** Includes ******/
#include "capability_registry.hpp"
#include <iostream>
#include <string>
#include <utility>

/****** Namespace ******/
namespace thecpuffin {

/****** Defines ******/

/****** Functions ******/
// Public

void CapabilityRegistry::Register(std::unique_ptr<Capability> capability) {
    capabilities_[capability->Name()] = std::move(capability);
}

McpResponse CapabilityRegistry::Dispatch(const McpRequest& request) const {
    const auto& params = request.Params();

    if (!params.is_object()) {
        return McpResponse::Error(request.Id(), JsonRpcError::kInvalidParams,
                                  "params must be an object");
    }

    if (!params.contains("tool_name") || !params["tool_name"].is_string()) {
        return McpResponse::Error(request.Id(), JsonRpcError::kInvalidParams,
                                  "Missing or invalid tool_name");
    }

    std::string tool_name = params["tool_name"];

    auto it = capabilities_.find(tool_name);
    if (it == capabilities_.end()) {
        return McpResponse::Error(request.Id(), JsonRpcError::kMethodNotFound,
                                  "Unknown tool: " + tool_name);
    }

    // Pass only the "args" object (if present) to the tool
    nlohmann::json args;
    if (params.contains("args")) {
        if (!params["args"].is_object()) {
            return McpResponse::Error(request.Id(), JsonRpcError::kInvalidParams,
                                      "args must be an object");
        }
        args = params["args"];
    } else {
        args = nlohmann::json::object();
    }

    // Build a new McpRequest for the capability with only args
    McpRequest capability_request(request.Id(), tool_name, args);

    return it->second->Handle(capability_request);
}

McpResponse CapabilityRegistry::ListTools(const McpRequest& request) const {
    nlohmann::json tools = nlohmann::json::array();

    for (const auto& [name, capability] : capabilities_) {
        tools.push_back({
            {"description", capability->Description()},
            {"name", name},
        });
    }

    nlohmann::json result = {
        {"tools", tools},
    };

    return McpResponse::Ok(request.Id(), result);
}

// Private

}  // namespace thecpuffin

// End of file
