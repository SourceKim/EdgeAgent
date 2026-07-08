#pragma once

#include <string>

#include "edgeagent/llm_client.hpp"

namespace edgeagent {

// Connection settings for an OpenAI-compatible chat completions API
// (LM Studio, vLLM, llama.cpp server, ...).
struct OpenAiCompatConfig {
    // Server base URL, scheme + host + port. Note: without TLS support
    // built in, only http:// endpoints work (fine for local servers).
    std::string baseUrl = "http://localhost:8080";
    // Model identifier passed through to the server.
    std::string model = "default";
    // Optional bearer token; sent as "Authorization: Bearer <key>".
    std::string apiKey;
    // Seconds to wait for a chat response.
    int readTimeoutSeconds = 120;
};

// LLM client for OpenAI-compatible APIs (POST /v1/chat/completions).
class OpenAiCompatLlmClient : public LlmClient {
public:
    explicit OpenAiCompatLlmClient(const OpenAiCompatConfig& config);

    // Sends the conversation and returns the assistant reply. Transport
    // or API failures are returned as assistant messages with an
    // "[error]" prefix; this method does not throw.
    Message chat(const std::vector<Message>& messages) override;

    // Builds the JSON request body ({model, messages}). Public and
    // static so it can be unit-tested without a server.
    static std::string buildChatRequestBody(
        const std::vector<Message>& messages,
        const std::string& model
    );

    // Parses a chat completions response into the assistant message.
    // Returns an "[error]"-prefixed message on API errors or bad JSON.
    static Message parseChatResponseBody(const std::string& body);

private:
    // Server, model and auth settings.
    OpenAiCompatConfig config_;
};

} // namespace edgeagent
