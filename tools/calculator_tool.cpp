#include "calculator_tool.hpp"

#include <cctype>
#include <cmath>
#include <cstdlib>
#include <sstream>

namespace edgeagent {

namespace {

void skipSpaces(const char*& p) {
    while (*p != '\0' && std::isspace(static_cast<unsigned char>(*p))) {
        ++p;
    }
}

// Parses a number (integer or simple decimal, optional leading sign).
// Returns false if no valid number starts at *p.
bool parseNumber(const char*& p, double& value) {
    char* end = nullptr;
    value = std::strtod(p, &end);
    if (end == p) {
        return false;
    }
    p = end;
    return true;
}

std::string formatNumber(double value) {
    // Print integral results without a decimal point (e.g. "3" not "3.000000").
    if (std::floor(value) == value && std::fabs(value) < 1e15) {
        std::ostringstream oss;
        oss << static_cast<long long>(value);
        return oss.str();
    }
    std::ostringstream oss;
    oss << value;
    return oss.str();
}

} // namespace

std::string CalculatorTool::name() const {
    return "calculator";
}

std::string CalculatorTool::description() const {
    return "Evaluates a simple binary expression like 1+2, 3-1, 2*5, 8/2.";
}

ToolResult CalculatorTool::execute(const std::string& input) {
    const char* p = input.c_str();

    skipSpaces(p);
    double lhs = 0.0;
    if (!parseNumber(p, lhs)) {
        return ToolResult::fail("Invalid expression: '" + input +
                                "'. Expected <number><op><number>.");
    }

    skipSpaces(p);
    const char op = *p;
    if (op != '+' && op != '-' && op != '*' && op != '/') {
        return ToolResult::fail("Invalid expression: '" + input +
                                "'. Expected operator +, -, * or /.");
    }
    ++p;

    skipSpaces(p);
    double rhs = 0.0;
    if (!parseNumber(p, rhs)) {
        return ToolResult::fail("Invalid expression: '" + input +
                                "'. Expected a number after the operator.");
    }

    skipSpaces(p);
    if (*p != '\0') {
        return ToolResult::fail("Invalid expression: '" + input +
                                "'. Unexpected trailing characters.");
    }

    double result = 0.0;
    switch (op) {
        case '+': result = lhs + rhs; break;
        case '-': result = lhs - rhs; break;
        case '*': result = lhs * rhs; break;
        case '/':
            if (rhs == 0.0) {
                return ToolResult::fail("Division by zero.");
            }
            result = lhs / rhs;
            break;
    }

    return ToolResult::ok(formatNumber(result));
}

} // namespace edgeagent
