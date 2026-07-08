#include "ollama_llm_client.hpp"

#include "httplib/httplib.h"
#include "nlohmann/json.hpp"

#include "edgeagent/message_json.hpp"

namespace edgeagent {

OllamaLlmClient::OllamaLlmClient(const OllamaConfig& config)
    : config_(config) {}

std::string OllamaLlmClient::buildChatRequestBody(
    const std::vector<Message>& messages,
    const std::string& model
) {
    nlohmann::json body;
    body["model"] = model;
    body["messages"] = messagesToJson(messages);
    body["stream"] = false;
    return body.dump();
}

Message OllamaLlmClient::parseChatResponseBody(const std::string& body) {
    nlohmann::json json = nlohmann::json::parse(body, nullptr, false);
    if (json.is_discarded()) {
        return Message(Role::Assistant,
                       "[error] Ollama returned invalid JSON.");
    }
    if (json.contains("error")) {
        return Message(Role::Assistant,
                       "[error] Ollama API error: " +
                           json["error"].dump());
    }
    if (!json.contains("message")) {
        return Message(Role::Assistant,
                       "[error] Ollama response has no 'message' field.");
    }
    Message reply = messageFromJson(json["message"]);
    reply.role = Role::Assistant;
    return reply;
}

Message OllamaLlmClient::chat(const std::vector<Message>& messages) {
    httplib::Client client(config_.baseUrl);
    client.set_connection_timeout(5, 0);
    client.set_read_timeout(config_.readTimeoutSeconds, 0);

    const std::string body = buildChatRequestBody(messages, config_.model);
    httplib::Result result = client.Post("/api/chat", body, "application/json");

    if (!result) {
        return Message(Role::Assistant,
                       "[error] Cannot reach Ollama at " + config_.baseUrl +
                           " (" + httplib::to_string(result.error()) + ").");
    }
    if (result->status != 200) {
        return Message(Role::Assistant,
                       "[error] Ollama returned HTTP " +
                           std::to_string(result->status) + ": " + result->body);
    }
    return parseChatResponseBody(result->body);
}

} // namespace edgeagent
