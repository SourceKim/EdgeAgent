#include "openai_compat_llm_client.hpp"

#include "httplib/httplib.h"
#include "nlohmann/json.hpp"

#include "edgeagent/message_json.hpp"

namespace edgeagent {

OpenAiCompatLlmClient::OpenAiCompatLlmClient(const OpenAiCompatConfig& config)
    : config_(config) {}

std::string OpenAiCompatLlmClient::buildChatRequestBody(
    const std::vector<Message>& messages,
    const std::string& model
) {
    nlohmann::json body;
    body["model"] = model;
    body["messages"] = messagesToJson(messages);
    return body.dump();
}

Message OpenAiCompatLlmClient::parseChatResponseBody(const std::string& body) {
    nlohmann::json json = nlohmann::json::parse(body, nullptr, false);
    if (json.is_discarded()) {
        return Message(Role::Assistant,
                       "[error] API returned invalid JSON.");
    }
    if (json.contains("error")) {
        const nlohmann::json& error = json["error"];
        const std::string detail =
            error.is_object() ? error.value("message", error.dump())
                              : error.dump();
        return Message(Role::Assistant, "[error] API error: " + detail);
    }
    if (!json.contains("choices") || json["choices"].empty()) {
        return Message(Role::Assistant,
                       "[error] API response has no choices.");
    }
    const nlohmann::json& choice = json["choices"][0];
    if (!choice.contains("message")) {
        return Message(Role::Assistant,
                       "[error] API choice has no 'message' field.");
    }
    Message reply = messageFromJson(choice["message"]);
    reply.role = Role::Assistant;
    return reply;
}

Message OpenAiCompatLlmClient::chat(const std::vector<Message>& messages) {
    httplib::Client client(config_.baseUrl);
    client.set_connection_timeout(5, 0);
    client.set_read_timeout(config_.readTimeoutSeconds, 0);

    httplib::Headers headers;
    if (!config_.apiKey.empty()) {
        headers.emplace("Authorization", "Bearer " + config_.apiKey);
    }

    const std::string body = buildChatRequestBody(messages, config_.model);
    httplib::Result result =
        client.Post("/v1/chat/completions", headers, body, "application/json");

    if (!result) {
        return Message(Role::Assistant,
                       "[error] Cannot reach API at " + config_.baseUrl +
                           " (" + httplib::to_string(result.error()) + ").");
    }
    if (result->status != 200) {
        return Message(Role::Assistant,
                       "[error] API returned HTTP " +
                           std::to_string(result->status) + ": " + result->body);
    }
    return parseChatResponseBody(result->body);
}

} // namespace edgeagent
