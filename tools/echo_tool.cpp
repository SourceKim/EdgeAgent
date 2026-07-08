#include "echo_tool.hpp"

namespace edgeagent {

std::string EchoTool::name() const {
    return "echo";
}

std::string EchoTool::description() const {
    return "Returns the input text unchanged.";
}

ToolResult EchoTool::execute(const std::string& input) {
    return ToolResult::ok(input);
}

} // namespace edgeagent
