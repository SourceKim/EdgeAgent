#pragma once

#include <string>

#include "edgeagent/agent_context.hpp"

namespace edgeagent {

// Minimal ReAct-style agent loop: feed the conversation to the LLM,
// execute tool calls it requests, and return the final answer.
//
// The LLM signals a tool invocation with a fixed text protocol (v0.1):
//   TOOL_CALL:<tool_name>:<input>
// Any other assistant message is treated as the final answer.
class ReactAgent {
public:
    // Copies the context; the shared components (LLM, registry, memory)
    // are still shared with the caller through their shared_ptrs.
    explicit ReactAgent(const AgentContext& context);

    // Runs one user turn through the agent loop and returns the final
    // assistant output. Errors (missing components, unknown tool, tool
    // failure, malformed tool call, iteration limit) are returned as
    // strings prefixed with "[error]"; this method does not throw.
    std::string run(const std::string& userInput);

private:
    // Agent configuration and shared runtime components.
    AgentContext context_;
};

} // namespace edgeagent
