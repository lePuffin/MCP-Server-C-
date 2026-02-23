/**
 * @file: protocol_test.cpp
 * @author: lePuffin
 * @date: 2026-02-23
 */

/****** Includes ******/
#include "capabilities/add_capability.hpp"
#include "capabilities/echo_capability.hpp"
#include "capabilities/reverse_capability.hpp"
#include "core/capability_registry.hpp"
#include "protocol/json_rpc.hpp"
#include "protocol/mcp_request.hpp"
#include "protocol/mcp_response.hpp"
#include "protocol/protocol_handler.hpp"

#include <nlohmann/json.hpp>

#include "CppUTest/TestHarness.h"

/****** Defines ******/

/****** Functions ******/
// Test group

// clang-format off
TEST_GROUP(ProtocolHandlerTests) {
  thecpuffin::ProtocolHandler handler;

  void setup() {
    // Code here will be called immediately before each test
  }
  void teardown() {
    // Code here will be called immediately after each test
  }
};
// clang-format on

// Tests
TEST(ProtocolHandlerTests, HandleInitializeReturnsProtocolInfo) {
    nlohmann::json         params = nlohmann::json::object();
    thecpuffin::McpRequest req(100, "initialize", params);

    thecpuffin::McpResponse resp = handler.HandleInitialize(req);

    CHECK_FALSE(resp.IsError());
    STRCMP_EQUAL("2026-01-01", resp.Result()["protocolVersion"].get<std::string>().c_str());
    STRCMP_EQUAL("thecpuffin-mcp-server",
                 resp.Result()["serverInfo"]["name"].get<std::string>().c_str());
}

// End of file
