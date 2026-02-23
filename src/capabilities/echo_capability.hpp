/**
 * @file: echo_capability.hpp
 * @brief Declares the EchoCapability capability implementation.
 *
 * This file defines the EchoCapability class, a concrete implementation
 * of the Capability interface responsible for echo-style MCP requests.
 *
 * @ingroup Capabilities
 *
 * The echo capability typically returns the input payload unchanged,
 * making it useful for testing, diagnostics, and protocol validation.
 *
 * @author: lePuffin
 * @copyright: Copyright (c) 2026 Carlos Estevao
 * @date: 2026-02-13
 */

#ifndef _echo_capability_hpp_
#define _echo_capability_hpp_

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

/**
 * @class AddCapability
 * @brief Capability that implements an "add" operation.
 *
 * AddCapability is a concrete Capability responsible for processing
 * MCP requests that perform an addition-related operation. The exact
 * semantics depend on the request payload interpreted by Handle().
 *
 * This class provides:
 * - A human-readable capability name
 * - A textual description of its purpose
 * - A JSON input schema describing accepted parameters
 * - The request handling logic
 */
class EchoCapability : public Capability {
 public:
    /**
     * @brief Default constructor.
     */
    EchoCapability() = default;

    /**
     * @brief Default destructor.
     */
    ~EchoCapability() = default;

    /**
     * @brief Returns the capability name.
     *
     * @return A string uniquely identifying this capability.
     */
    std::string Name() const override;

    /**
     * @brief Handles an incoming MCP request.
     *
     * This method processes the provided request and generates
     * an appropriate response based on the capability logic.
     *
     * @param request The MCP request to handle.
     * @return The generated MCP response.
     */
    McpResponse Handle(const McpRequest& request) override;

    /**
     * @brief Provides a human-readable description of the capability.
     *
     * @return A descriptive string explaining the capability’s purpose.
     */
    std::string Description() const override;

    /**
     * @brief Returns the JSON schema describing accepted inputs.
     *
     * The schema defines the structure and constraints of the request
     * parameters expected by this capability.
     *
     * @return A JSON object representing the input schema.
     */
    nlohmann::json InputSchema() const override;
};

};  // namespace thecpuffin

#endif  // _echo_capability_hpp_

// End of file
