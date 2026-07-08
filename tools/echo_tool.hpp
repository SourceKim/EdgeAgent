#pragma once

#include "edgeagent/tool.hpp"

namespace edgeagent {

// Returns its input unchanged.
class EchoTool : public Tool {
public:
    std::string name() const override;
    std::string description() const override;
    ToolResult execute(const std::string& input) override;
};

} // namespace edgeagent
