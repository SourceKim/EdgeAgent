#pragma once

#include "edgeagent/tool.hpp"

namespace edgeagent {

// Evaluates a single binary expression: <number><op><number>
// Supported operators: + - * /
// Supports integers, simple decimals and negative numbers.
// No parentheses, no operator precedence (v0.1 by design).
class CalculatorTool : public Tool {
public:
    // Returns "calculator".
    std::string name() const override;

    // Returns a one-line description of the tool.
    std::string description() const override;

    // Parses and evaluates the expression. Fails with a descriptive
    // error on malformed input or division by zero.
    ToolResult execute(const std::string& input) override;
};

} // namespace edgeagent
