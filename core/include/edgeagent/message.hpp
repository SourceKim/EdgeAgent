#pragma once

#include <string>

namespace edgeagent {

// Who produced a message in a conversation.
enum class Role {
    System,     // runtime instructions (system prompt)
    User,       // end-user input
    Assistant,  // LLM reply
    Tool        // tool execution result
};

// A single unit of conversation exchanged between the agent, the LLM and
// tools. This is the only data type that flows through the whole runtime.
struct Message {
    // Who produced this message.
    Role role;
    // Message body (user text, LLM reply, tool output, ...).
    std::string content;
    // Producer name; set to the tool name for Role::Tool, empty otherwise.
    std::string name;

    // Creates an empty user message.
    Message()
        : role(Role::User) {}

    // Creates a message without a producer name.
    Message(Role role, const std::string& content)
        : role(role), content(content) {}

    // Creates a message with a producer name (typically a tool name).
    Message(Role role, const std::string& content, const std::string& name)
        : role(role), content(content), name(name) {}
};

// Returns the lowercase wire name of a role, e.g. Role::User -> "user".
inline std::string roleToString(Role role) {
    switch (role) {
        case Role::System:    return "system";
        case Role::User:      return "user";
        case Role::Assistant: return "assistant";
        case Role::Tool:      return "tool";
    }
    return "unknown";
}

} // namespace edgeagent
