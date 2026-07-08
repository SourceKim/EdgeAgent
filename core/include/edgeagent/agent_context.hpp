#pragma once

#include <memory>
#include <string>

#include "edgeagent/llm_client.hpp"
#include "edgeagent/memory.hpp"
#include "edgeagent/tool_registry.hpp"

namespace edgeagent {

// Everything a running agent needs: prompt, limits and shared runtime
// components. The components are injected by the caller (e.g. the CLI);
// AgentContext does not create them.
class AgentContext {
public:
    // System prompt prepended to every LLM call.
    std::string systemPrompt;
    // Maximum number of agent-loop iterations per user turn.
    int maxIterations;

    // LLM used for chat completions (injected, required).
    std::shared_ptr<LlmClient> llmClient;
    // Tools available to the agent (injected, required).
    std::shared_ptr<ToolRegistry> toolRegistry;
    // Conversation memory shared across turns (injected, required).
    std::shared_ptr<Memory> memory;

    // Initializes prompt and iteration defaults; components stay null.
    AgentContext()
        : systemPrompt("You are EdgeAgent, a lightweight local C++ agent runtime."),
          maxIterations(5) {}
};

} // namespace edgeagent
