#pragma once

#include <string>

#include "edgeagent/agent_context.hpp"

namespace edgeagent {

// Minimal ReAct-style agent loop.
//
// The LLM signals a tool invocation with a fixed text protocol (v0.1):
//   TOOL_CALL:<tool_name>:<input>
// Any other assistant message is treated as the final answer.
class ReactAgent {
public:
    explicit ReactAgent(const AgentContext& context);

    // Runs one user turn through the agent loop and returns the final
    // assistant output (or an error description).
    std::string run(const std::string& userInput);

private:
    AgentContext context_;
};

} // namespace edgeagent
