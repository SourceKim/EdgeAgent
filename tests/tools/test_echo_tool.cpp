#include "doctest.h"

#include "echo_tool.hpp"

using namespace edgeagent;

TEST_CASE("EchoTool exposes name and description") {
    EchoTool echo;
    CHECK(echo.name() == "echo");
    CHECK_FALSE(echo.description().empty());
}

TEST_CASE("EchoTool returns its input unchanged") {
    EchoTool echo;

    const ToolResult result = echo.execute("hello world");
    CHECK(result.success);
    CHECK(result.output == "hello world");
}

TEST_CASE("EchoTool echoes empty input") {
    EchoTool echo;

    const ToolResult result = echo.execute("");
    CHECK(result.success);
    CHECK(result.output.empty());
}
