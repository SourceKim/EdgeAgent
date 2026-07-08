#pragma once

#include <string>

#include "edgeagent/llm_client.hpp"

namespace edgeagent {

// Connection settings for a local Ollama server.
struct OllamaConfig {
    // Server base URL, scheme + host + port.
    std::string baseUrl = "http://localhost:11434";
    // Model name as known to Ollama, e.g. "llama3.2".
    std::string model = "llama3.2";
    // Seconds to wait for a chat response (LLMs can be slow).
    int readTimeoutSeconds = 120;
};

// LLM client backed by the Ollama chat API (POST /api/chat, non-streaming).
class OllamaLlmClient : public LlmClient {
public:
    explicit OllamaLlmClient(const OllamaConfig& config);

    // Sends the conversation to Ollama and returns the assistant reply.
    // Transport or API failures are returned as assistant messages with
    // an "[error]" prefix; this method does not throw.
    Message chat(const std::vector<Message>& messages) override;

    // Builds the JSON request body ({model, messages, stream:false}).
    // Public and static so it can be unit-tested without a server.
    static std::string buildChatRequestBody(
        const std::vector<Message>& messages,
        const std::string& model
    );

    // Parses an /api/chat response body into the assistant message.
    // Returns an "[error]"-prefixed message on API errors or bad JSON.
    static Message parseChatResponseBody(const std::string& body);

private:
    // Server and model settings.
    OllamaConfig config_;
};

} // namespace edgeagent
