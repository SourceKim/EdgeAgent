#include <iostream>
#include <memory>
#include <string>

#include "edgeagent/agent_context.hpp"
#include "edgeagent/react_agent.hpp"

#include "mock_llm_client.hpp"
#include "echo_tool.hpp"
#include "calculator_tool.hpp"

int main() {
    using namespace edgeagent;

    auto registry = std::make_shared<ToolRegistry>();
    registry->registerTool(std::make_shared<EchoTool>());
    registry->registerTool(std::make_shared<CalculatorTool>());

    AgentContext context;
    context.llmClient = std::make_shared<MockLlmClient>();
    context.toolRegistry = registry;
    context.memory = std::make_shared<Memory>();

    ReactAgent agent(context);

    std::cout << "EdgeAgent CLI started." << std::endl;
    std::cout << "Type 'exit' to quit." << std::endl;
    std::cout << std::endl;

    std::string line;
    while (true) {
        std::cout << "> " << std::flush;
        if (!std::getline(std::cin, line)) {
            break; // EOF (e.g. piped input ended)
        }
        if (line == "exit") {
            break;
        }
        if (line.empty()) {
            continue;
        }

        const std::string answer = agent.run(line);
        std::cout << "Assistant: " << answer << std::endl;
        std::cout << std::endl;
    }

    return 0;
}
