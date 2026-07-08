#include "doctest.h"

#include "nlohmann/json.hpp"

#include "ollama_llm_client.hpp"

using namespace edgeagent;

TEST_CASE("OllamaLlmClient builds a non-streaming chat request") {
    std::vector<Message> messages;
    messages.push_back(Message(Role::System, "prompt"));
    messages.push_back(Message(Role::User, "hi"));

    const std::string body =
        OllamaLlmClient::buildChatRequestBody(messages, "llama3.2");
    const nlohmann::json json = nlohmann::json::parse(body);

    CHECK(json.at("model") == "llama3.2");
    CHECK(json.at("stream") == false);
    REQUIRE(json.at("messages").size() == 2);
    CHECK(json.at("messages")[0].at("role") == "system");
    CHECK(json.at("messages")[1].at("content") == "hi");
}

TEST_CASE("OllamaLlmClient parses a chat response") {
    const std::string body = R"({
        "model": "llama3.2",
        "message": {"role": "assistant", "content": "hello there"},
        "done": true
    })";

    const Message reply = OllamaLlmClient::parseChatResponseBody(body);
    CHECK(reply.role == Role::Assistant);
    CHECK(reply.content == "hello there");
}

TEST_CASE("OllamaLlmClient reports API errors") {
    const std::string body = R"({"error": "model not found"})";

    const Message reply = OllamaLlmClient::parseChatResponseBody(body);
    CHECK(reply.content.find("[error]") != std::string::npos);
    CHECK(reply.content.find("model not found") != std::string::npos);
}

TEST_CASE("OllamaLlmClient reports malformed responses") {
    const Message reply = OllamaLlmClient::parseChatResponseBody("not json");
    CHECK(reply.content.find("[error]") != std::string::npos);
}
