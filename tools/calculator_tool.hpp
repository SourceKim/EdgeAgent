#pragma once

#include "edgeagent/tool.hpp"

namespace edgeagent {

// Evaluates a single binary expression: <number><op><number>
// Supported operators: + - * /
// Supports integers, simple decimals and negative numbers.
// No parentheses, no operator precedence (v0.1 by design).
class CalculatorTool : public Tool {
public:
    std::string name() const override;
    std::string description() const override;
    ToolResult execute(const std::string& input) override;
};

} // namespace edgeagent
