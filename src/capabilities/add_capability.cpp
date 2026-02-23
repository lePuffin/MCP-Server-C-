/**
 * @file: add_capability.cpp
 * @author: lePuffin
 * @date: 2026-02-21
 */

/****** Includes ******/
#include "add_capability.hpp"
#include <string>

/****** Namespace ******/
namespace thecpuffin {

/****** Defines ******/

/****** Functions ******/
// Public

std::string AddCapability::Name() const {
    return "add";
}

std::string AddCapability::Description() const {
    return "Adds two numbers.";
}

nlohmann::json AddCapability::InputSchema() const {
    return {
        {"type", "object"},
        {"properties",
         {
             {"a", {{"type", "number"}}},
             {"b", {{"type", "number"}}},
         }},
        {"required", {"a", "b"}},
    };
}

McpResponse AddCapability::Handle(const McpRequest& request) {
    const auto& params = request.Params();

    if (!params.contains("a") || !params.contains("b")) {
        return McpResponse::Error(request.Id(), JsonRpcError::kInvalidParams,
                                  "Parameters a and b are required");
    }

    double a = params["a"].get<double>();
    double b = params["b"].get<double>();

    return McpResponse::Ok(request.Id(), {{"sum", a + b}});
}

// Private

}  // namespace thecpuffin

// End of file
