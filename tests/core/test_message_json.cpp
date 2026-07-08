#include "doctest.h"

#include "edgeagent/message_json.hpp"

using namespace edgeagent;

TEST_CASE("roleFromString is the inverse of roleToString") {
    CHECK(roleFromString("system") == Role::System);
    CHECK(roleFromString("user") == Role::User);
    CHECK(roleFromString("assistant") == Role::Assistant);
    CHECK(roleFromString("tool") == Role::Tool);
    // Unknown strings fall back to Role::User.
    CHECK(roleFromString("garbage") == Role::User);
}

TEST_CASE("messageToJson emits role and content") {
    const nlohmann::json json = messageToJson(Message(Role::User, "hi"));
    CHECK(json.at("role") == "user");
    CHECK(json.at("content") == "hi");
    CHECK_FALSE(json.contains("name"));
}

TEST_CASE("messageToJson includes name only when set") {
    const Message toolMessage(Role::Tool, "42", "calculator");
    const nlohmann::json json = messageToJson(toolMessage);
    CHECK(json.at("role") == "tool");
    CHECK(json.at("name") == "calculator");
}

TEST_CASE("messageFromJson parses a full object") {
    const nlohmann::json json = {
        {"role", "assistant"},
        {"content", "hello"},
    };
    const Message message = messageFromJson(json);
    CHECK(message.role == Role::Assistant);
    CHECK(message.content == "hello");
    CHECK(message.name.empty());
}

TEST_CASE("messageFromJson tolerates missing fields") {
    const Message message = messageFromJson(nlohmann::json::object());
    CHECK(message.role == Role::User);
    CHECK(message.content.empty());
}

TEST_CASE("messages round-trip through JSON") {
    std::vector<Message> original;
    original.push_back(Message(Role::System, "prompt"));
    original.push_back(Message(Role::User, "question"));
    original.push_back(Message(Role::Tool, "result", "echo"));

    const nlohmann::json json = messagesToJson(original);
    REQUIRE(json.is_array());
    REQUIRE(json.size() == 3);

    const std::vector<Message> parsed = messagesFromJson(json);
    REQUIRE(parsed.size() == 3);
    CHECK(parsed[0].role == Role::System);
    CHECK(parsed[1].content == "question");
    CHECK(parsed[2].name == "echo");
}
