#pragma once

#include <vector>

#include "edgeagent/message.hpp"

namespace edgeagent {

// Abstract LLM client interface.
//
// v0.1 only supports plain chat. Planned extensions (added as new virtual
// methods, keeping this interface backward compatible):
//   - chatWithTools:    native tool calling
//   - streamChat:       token streaming via callback
//   - structuredOutput: schema-constrained responses
class LlmClient {
public:
    virtual ~LlmClient() = default;

    virtual Message chat(
        const std::vector<Message>& messages
    ) = 0;
};

} // namespace edgeagent
