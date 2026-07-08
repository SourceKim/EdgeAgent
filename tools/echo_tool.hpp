#pragma once

#include "edgeagent/tool.hpp"

namespace edgeagent {

// Trivial tool that returns its input unchanged. Mainly used to verify
// the tool-call pipeline end to end.
class EchoTool : public Tool {
public:
    // Returns "echo".
    std::string name() const override;

    // Returns a one-line description of the tool.
    std::string description() const override;

    // Always succeeds, echoing the input back as output.
    ToolResult execute(const std::string& input) override;
};

} // namespace edgeagent
