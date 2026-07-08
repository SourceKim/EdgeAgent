#pragma once

#include <memory>
#include <string>

#include "edgeagent/llm_client.hpp"
#include "edgeagent/memory.hpp"
#include "edgeagent/tool_registry.hpp"

namespace edgeagent {

// Holds everything a running agent needs: prompt, limits and shared
// runtime components.
class AgentContext {
public:
    std::string systemPrompt;
    int maxIterations;

    std::shared_ptr<LlmClient> llmClient;
    std::shared_ptr<ToolRegistry> toolRegistry;
    std::shared_ptr<Memory> memory;

    AgentContext()
        : systemPrompt("You are EdgeAgent, a lightweight local C++ agent runtime."),
          maxIterations(5) {}
};

} // namespace edgeagent
