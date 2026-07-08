#include "doctest.h"

#include "calculator_tool.hpp"

using namespace edgeagent;

TEST_CASE("CalculatorTool evaluates the four operators") {
    CalculatorTool calc;
    CHECK(calc.execute("1+2").output == "3");
    CHECK(calc.execute("3-1").output == "2");
    CHECK(calc.execute("2*5").output == "10");
    CHECK(calc.execute("8/2").output == "4");
}

TEST_CASE("CalculatorTool supports decimals and negatives") {
    CalculatorTool calc;
    CHECK(calc.execute("1.5+2.5").output == "4");
    CHECK(calc.execute("-1+2").output == "1");
    CHECK(calc.execute("0.5*4").output == "2");
    CHECK(calc.execute("1/4").output == "0.25");
}

TEST_CASE("CalculatorTool tolerates spaces") {
    CalculatorTool calc;
    const ToolResult result = calc.execute(" 1 + 2 ");
    CHECK(result.success);
    CHECK(result.output == "3");
}

TEST_CASE("CalculatorTool rejects division by zero") {
    CalculatorTool calc;
    const ToolResult result = calc.execute("1/0");
    CHECK_FALSE(result.success);
    CHECK(result.error.find("Division by zero") != std::string::npos);
}

TEST_CASE("CalculatorTool rejects invalid expressions") {
    CalculatorTool calc;
    CHECK_FALSE(calc.execute("abc").success);
    CHECK_FALSE(calc.execute("1+").success);
    CHECK_FALSE(calc.execute("+2").success);
    CHECK_FALSE(calc.execute("1%2").success);
    CHECK_FALSE(calc.execute("1+2+3").success);
    CHECK_FALSE(calc.execute("").success);
}
