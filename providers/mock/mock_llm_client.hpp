#pragma once

#include "edgeagent/llm_client.hpp"

namespace edgeagent {

// Offline mock LLM used to exercise the agent loop without any network
// access.
//
// Rules (based on the latest user message):
//   contains "echo <text>" -> "TOOL_CALL:echo:<text>"
//   contains "calc <expr>" -> "TOOL_CALL:calculator:<expr>"
//   otherwise              -> "Hello, I am EdgeAgent."
class MockLlmClient : public LlmClient {
public:
    Message chat(const std::vector<Message>& messages) override;
};

} // namespace edgeagent
