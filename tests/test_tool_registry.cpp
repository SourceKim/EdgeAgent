#include "doctest.h"

#include <stdexcept>

#include "edgeagent/tool_registry.hpp"
#include "echo_tool.hpp"

using namespace edgeagent;

namespace {

// Tool that always throws, for exception-safety tests.
class ThrowingTool : public Tool {
public:
    std::string name() const override { return "throwing"; }
    std::string description() const override { return "Always throws."; }
    ToolResult execute(const std::string&) override {
        throw std::runtime_error("boom");
    }
};

} // namespace

TEST_CASE("ToolRegistry registers and finds tools") {
    ToolRegistry registry;
    registry.registerTool(std::make_shared<EchoTool>());

    CHECK(registry.hasTool("echo"));
    CHECK(static_cast<bool>(registry.getTool("echo")));
    CHECK(registry.listToolNames().size() == 1);
}

TEST_CASE("ToolRegistry ignores null tools") {
    ToolRegistry registry;
    registry.registerTool(nullptr);
    CHECK(registry.listToolNames().empty());
}

TEST_CASE("ToolRegistry reports unknown tools") {
    ToolRegistry registry;
    CHECK_FALSE(registry.hasTool("missing"));
    CHECK_FALSE(static_cast<bool>(registry.getTool("missing")));

    const ToolResult result = registry.executeTool("missing", "input");
    CHECK_FALSE(result.success);
    CHECK(result.error.find("Tool not found") != std::string::npos);
}

TEST_CASE("ToolRegistry executes registered tools") {
    ToolRegistry registry;
    registry.registerTool(std::make_shared<EchoTool>());

    const ToolResult result = registry.executeTool("echo", "hello");
    CHECK(result.success);
    CHECK(result.output == "hello");
}

TEST_CASE("ToolRegistry converts tool exceptions into failed results") {
    ToolRegistry registry;
    registry.registerTool(std::make_shared<ThrowingTool>());

    const ToolResult result = registry.executeTool("throwing", "");
    CHECK_FALSE(result.success);
    CHECK(result.error.find("boom") != std::string::npos);
}
