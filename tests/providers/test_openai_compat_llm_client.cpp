#include "doctest.h"

#include "nlohmann/json.hpp"

#include "openai_compat_llm_client.hpp"

using namespace edgeagent;

TEST_CASE("OpenAiCompatLlmClient builds a chat completions request") {
    std::vector<Message> messages;
    messages.push_back(Message(Role::System, "prompt"));
    messages.push_back(Message(Role::User, "hi"));

    const std::string body =
        OpenAiCompatLlmClient::buildChatRequestBody(messages, "gpt-4o-mini");
    const nlohmann::json json = nlohmann::json::parse(body);

    CHECK(json.at("model") == "gpt-4o-mini");
    REQUIRE(json.at("messages").size() == 2);
    CHECK(json.at("messages")[0].at("role") == "system");
    CHECK(json.at("messages")[1].at("content") == "hi");
}

TEST_CASE("OpenAiCompatLlmClient parses a chat completions response") {
    const std::string body = R"({
        "choices": [
            {"message": {"role": "assistant", "content": "hello there"}}
        ]
    })";

    const Message reply = OpenAiCompatLlmClient::parseChatResponseBody(body);
    CHECK(reply.role == Role::Assistant);
    CHECK(reply.content == "hello there");
}

TEST_CASE("OpenAiCompatLlmClient reports API errors") {
    const std::string body = R"({"error": {"message": "invalid api key"}})";

    const Message reply = OpenAiCompatLlmClient::parseChatResponseBody(body);
    CHECK(reply.content.find("[error]") != std::string::npos);
    CHECK(reply.content.find("invalid api key") != std::string::npos);
}

TEST_CASE("OpenAiCompatLlmClient reports empty choices") {
    const Message reply =
        OpenAiCompatLlmClient::parseChatResponseBody(R"({"choices": []})");
    CHECK(reply.content.find("[error]") != std::string::npos);
}

TEST_CASE("OpenAiCompatLlmClient reports malformed responses") {
    const Message reply = OpenAiCompatLlmClient::parseChatResponseBody("not json");
    CHECK(reply.content.find("[error]") != std::string::npos);
}
