#include "doctest.h"

#include "edgeagent/memory.hpp"

using namespace edgeagent;

TEST_CASE("Memory stores messages in insertion order") {
    Memory memory;
    memory.addMessage(Message(Role::User, "first"));
    memory.addMessage(Message(Role::Assistant, "second"));

    const auto messages = memory.messages();
    REQUIRE(messages.size() == 2);
    CHECK(messages[0].content == "first");
    CHECK(messages[1].content == "second");
}

TEST_CASE("Memory drops oldest messages beyond the limit") {
    Memory memory(3);
    memory.addMessage(Message(Role::User, "1"));
    memory.addMessage(Message(Role::User, "2"));
    memory.addMessage(Message(Role::User, "3"));
    memory.addMessage(Message(Role::User, "4"));

    const auto messages = memory.messages();
    REQUIRE(messages.size() == 3);
    CHECK(messages[0].content == "2");
    CHECK(messages[2].content == "4");
}

TEST_CASE("Memory with limit zero keeps at least one message") {
    Memory memory(0);
    memory.addMessage(Message(Role::User, "a"));
    memory.addMessage(Message(Role::User, "b"));

    const auto messages = memory.messages();
    REQUIRE(messages.size() == 1);
    CHECK(messages[0].content == "b");
}

TEST_CASE("Memory clear removes all messages") {
    Memory memory;
    memory.addMessage(Message(Role::User, "x"));
    memory.clear();
    CHECK(memory.messages().empty());
}
