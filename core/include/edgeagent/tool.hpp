#pragma once

#include <string>

namespace edgeagent {

struct ToolResult {
    bool success;
    std::string output;
    std::string error;

    static ToolResult ok(const std::string& output) {
        ToolResult result;
        result.success = true;
        result.output = output;
        return result;
    }

    static ToolResult fail(const std::string& error) {
        ToolResult result;
        result.success = false;
        result.error = error;
        return result;
    }
};

class Tool {
public:
    virtual ~Tool() = default;

    virtual std::string name() const = 0;
    virtual std::string description() const = 0;

    // v0.1 uses a plain string as tool input. Structured (JSON) parameters
    // are planned for a later version.
    virtual ToolResult execute(const std::string& input) = 0;
};

} // namespace edgeagent
