/**
 * @file: reverse_capability.hpp
 * @brief Implements the ReverseCapability capability.
 *
 * This file contains the implementation of ReverseCapability, a concrete
 * capability that processes MCP requests by reversing a provided string.
 *
 * @ingroup Capabilities
 *
 * The capability expects a JSON object containing a `text` field and
 * returns the reversed string in the response payload.
 *
 * @author: lePuffin
 * @copyright: Copyright (c) 2026 Carlos Estevao
 * @date: 2026-02-21
 */

#ifndef _reverse_capability_hpp_
#define _reverse_capability_hpp_

/****** Includes ******/
#include <string>

#include <nlohmann/json.hpp>

#include "core/capability.hpp"
#include "protocol/mcp_request.hpp"
#include "protocol/mcp_response.hpp"

/****** Namespace ******/
namespace thecpuffin {

/****** Defines ******/

/****** Classes ******/

class ReverseCapability : public Capability {
 public:
    /**
     * @brief Default constructor.
     */
    ReverseCapability() = default;

    /**
     * @brief Default destructor.
     */
    ~ReverseCapability() = default;

    /**
     * @brief Returns the capability name.
     *
     * @return The unique capability identifier.
     */
    std::string Name() const override;

    /**
     * @brief Returns a human-readable description of the capability.
     *
     * @return A brief description of the capability behaviour.
     */
    McpResponse Handle(const McpRequest& request) override;

    /**
     * @brief Returns the JSON schema describing accepted inputs.
     *
     * The schema defines the parameters required by the reverse capability.
     * A single string parameter named `text` is expected.
     *
     * @return JSON schema for capability input validation.
     */
    std::string Description() const override;

    /**
     * @brief Handles an incoming MCP request.
     *
     * Validates the request parameters, reverses the provided string,
     * and generates a corresponding MCP response.
     *
     * @param request The MCP request to process.
     * @return McpResponse containing the reversed string or an error.
     */
    nlohmann::json InputSchema() const override;
};

};  // namespace thecpuffin

#endif  // _reverse_capability_hpp_

// End of file
