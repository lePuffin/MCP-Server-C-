/**
 * @file: registry_test.cpp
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
TEST_GROUP(CapabilityRegistryTests) {
  thecpuffin::CapabilityRegistry registry;

  void setup() {
    registry.Register(std::make_unique<thecpuffin::EchoCapability>());
    registry.Register(std::make_unique<thecpuffin::ReverseCapability>());
    registry.Register(std::make_unique<thecpuffin::AddCapability>());
  }
  void teardown() {
    // Code here will be called immediately after each test
  }
};
// clang-format on

// Tests
TEST(CapabilityRegistryTests, DispatchEchoCapability) {
    nlohmann::json args   = {{"message", "unit"}};
    nlohmann::json params = {{"tool_name", "echo"}, {"args", args}};

    thecpuffin::McpRequest req(10, "tools/call", params);

    thecpuffin::McpResponse resp = registry.Dispatch(req);

    CHECK_FALSE(resp.IsError());
    STRCMP_EQUAL("unit", resp.Result()["message"].get<std::string>().c_str());
}

TEST(CapabilityRegistryTests, DispatchReverseCapability) {
    nlohmann::json args   = {{"text", "abcd"}};
    nlohmann::json params = {{"tool_name", "reverse"}, {"args", args}};

    thecpuffin::McpRequest  req(11, "tools/call", params);
    thecpuffin::McpResponse resp = registry.Dispatch(req);

    CHECK_FALSE(resp.IsError());
    STRCMP_EQUAL("dcba", resp.Result()["reversed"].get<std::string>().c_str());
}

TEST(CapabilityRegistryTests, DispatchUnknownMethodReturnsError) {
    nlohmann::json params = {{"tool_name", "nonexistent"}, {"args", nlohmann::json::object()}};

    thecpuffin::McpRequest req(12, "tools/call", params);

    thecpuffin::McpResponse resp = registry.Dispatch(req);

    CHECK_TRUE(resp.IsError());
    auto json = nlohmann::json::parse(resp.ToJson());
    LONGS_EQUAL(static_cast<int>(thecpuffin::JsonRpcError::kMethodNotFound),
                json["error"]["code"].get<int>());
}

TEST(CapabilityRegistryTests, DispatchMissingArgsIsHandled) {
    // args is optional — should default to empty object
    nlohmann::json params = {{"tool_name", "echo"}};

    thecpuffin::McpRequest  req(13, "tools/call", params);
    thecpuffin::McpResponse resp = registry.Dispatch(req);

    // EchoCapability requires "message" → should fail because args is empty
    CHECK_TRUE(resp.IsError());
    auto json = nlohmann::json::parse(resp.ToJson());
    LONGS_EQUAL(static_cast<int>(thecpuffin::JsonRpcError::kInvalidParams),
                json["error"]["code"].get<int>());
}

// End of file
