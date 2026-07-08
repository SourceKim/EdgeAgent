#include "doctest.h"

#include "mock_llm_client.hpp"

using namespace edgeagent;

namespace {

Message chatWithUserInput(const std::string& input) {
    MockLlmClient client;
    std::vector<Message> messages;
    messages.push_back(Message(Role::System, "prompt"));
    messages.push_back(Message(Role::User, input));
    return client.chat(messages);
}

} // namespace

TEST_CASE("MockLlmClient maps echo input to a tool call") {
    const Message reply = chatWithUserInput("echo hello");
    CHECK(reply.role == Role::Assistant);
    CHECK(reply.content == "TOOL_CALL:echo:hello");
}

TEST_CASE("MockLlmClient maps calc input to a tool call") {
    const Message reply = chatWithUserInput("calc 1+2");
    CHECK(reply.content == "TOOL_CALL:calculator:1+2");
}

TEST_CASE("MockLlmClient answers plainly otherwise") {
    const Message reply = chatWithUserInput("hello");
    CHECK(reply.content == "Hello, I am EdgeAgent.");
}

TEST_CASE("MockLlmClient uses the latest user message") {
    MockLlmClient client;
    std::vector<Message> messages;
    messages.push_back(Message(Role::User, "echo old"));
    messages.push_back(Message(Role::Assistant, "TOOL_CALL:echo:old"));
    messages.push_back(Message(Role::User, "calc 2*2"));

    CHECK(client.chat(messages).content == "TOOL_CALL:calculator:2*2");
}
