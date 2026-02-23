/**
 * @file: reverse_capability.cpp
 * @author: lePuffin
 * @date: 2026-02-21
 */

/****** Includes ******/
#include "reverse_capability.hpp"
#include <algorithm>
#include <string>

/****** Namespace ******/
namespace thecpuffin {

/****** Defines ******/

/****** Functions ******/
// Public

std::string ReverseCapability::Name() const {
    return "reverse";
}

std::string ReverseCapability::Description() const {
    return "Reverses the input string.";
}

nlohmann::json ReverseCapability::InputSchema() const {
    return {
        {"type", "object"},
        {"properties",
         {
             {"text",
              {
                  {"type", "string"},
                  {"description", "Text to reverse"},
              }},
         }},
        {"required", {"text"}},
    };
}

McpResponse ReverseCapability::Handle(const McpRequest& request) {
    const auto& params = request.Params();

    if (!params.contains("text")) {
        return McpResponse::Error(request.Id(), JsonRpcError::kInvalidParams,
                                  "Missing parameter: text");
    }

    std::string text = params["text"].get<std::string>();
    std::reverse(text.begin(), text.end());

    return McpResponse::Ok(request.Id(), {{"reversed", text}});
}

// Private

}  // namespace thecpuffin

// End of file
