#include "mock_llm_client.hpp"

namespace edgeagent {

namespace {

// Finds the last user message; returns an empty string if there is none.
std::string lastUserContent(const std::vector<Message>& messages) {
    for (auto it = messages.rbegin(); it != messages.rend(); ++it) {
        if (it->role == Role::User) {
            return it->content;
        }
    }
    return std::string();
}

} // namespace

Message MockLlmClient::chat(const std::vector<Message>& messages) {
    const std::string input = lastUserContent(messages);

    const std::string echoPrefix = "echo ";
    const std::string calcPrefix = "calc ";

    std::size_t pos = input.find(echoPrefix);
    if (pos != std::string::npos) {
        const std::string payload = input.substr(pos + echoPrefix.size());
        return Message(Role::Assistant, "TOOL_CALL:echo:" + payload);
    }

    pos = input.find(calcPrefix);
    if (pos != std::string::npos) {
        const std::string payload = input.substr(pos + calcPrefix.size());
        return Message(Role::Assistant, "TOOL_CALL:calculator:" + payload);
    }

    return Message(Role::Assistant, "Hello, I am EdgeAgent.");
}

} // namespace edgeagent
