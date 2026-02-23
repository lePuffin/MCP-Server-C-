/**
 * @file: capabilities_test.cpp
 * @brief: Test example for CppUTest framework
 * @author: lePuffin
 * @copyright: Copyright (c) 2026 Carlos Estevao
 * @date: 2026-02-10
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

// clang-format off
TEST_GROUP(CapabilityTests) {
  void setup() {
    // Code here will be called immediately before each test
  }
  void teardown() {
    // Code here will be called immediately after each test
  }
};
// clang-format on

TEST(CapabilityTests, EchoCapabilityReturnsSameString) {
    thecpuffin::EchoCapability echo;
    nlohmann::json             params = {{"message", "hello"}};

    thecpuffin::McpRequest  req(1, "tools/call", params);
    thecpuffin::McpResponse resp = echo.Handle(req);

    CHECK_FALSE(resp.IsError());
    STRCMP_EQUAL("hello", resp.Result()["message"].get<std::string>().c_str());
}

TEST(CapabilityTests, ReverseCapabilityReversesString) {
    thecpuffin::ReverseCapability rev;
    nlohmann::json                params = {{"text", "abcd"}};
    thecpuffin::McpRequest        req(2, "tools/call", params);

    thecpuffin::McpResponse resp = rev.Handle(req);

    CHECK_FALSE(resp.IsError());
    STRCMP_EQUAL("dcba", resp.Result()["reversed"].get<std::string>().c_str());
}

TEST(CapabilityTests, AddCapabilitySumsValues) {
    thecpuffin::AddCapability add;
    nlohmann::json            params = {{"a", 5}, {"b", 7}};
    thecpuffin::McpRequest    req(3, "tools/call", params);

    thecpuffin::McpResponse resp = add.Handle(req);

    CHECK_FALSE(resp.IsError());
    LONGS_EQUAL(12, resp.Result()["sum"].get<int>());
}

// End of file
