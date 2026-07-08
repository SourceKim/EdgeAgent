#pragma once

#include <string>

namespace edgeagent {

// Outcome of a tool execution. Construct via ok() / fail() so that the
// success flag and the corresponding field always stay consistent.
struct ToolResult {
    // True when the tool executed successfully.
    bool success;
    // Tool output; only meaningful when success is true.
    std::string output;
    // Error description; only meaningful when success is false.
    std::string error;

    // Creates a successful result carrying the tool output.
    static ToolResult ok(const std::string& output) {
        ToolResult result;
        result.success = true;
        result.output = output;
        return result;
    }

    // Creates a failed result carrying an error description.
    static ToolResult fail(const std::string& error) {
        ToolResult result;
        result.success = false;
        result.error = error;
        return result;
    }
};

// Abstract base class for all tools the agent can invoke.
class Tool {
public:
    virtual ~Tool() = default;

    // Unique tool identifier used for registry lookup, e.g. "echo".
    virtual std::string name() const = 0;

    // One-line human/LLM readable summary of what the tool does.
    virtual std::string description() const = 0;

    // Runs the tool. v0.1 uses a plain string as input; structured (JSON)
    // parameters are planned for a later version.
    virtual ToolResult execute(const std::string& input) = 0;
};

} // namespace edgeagent
