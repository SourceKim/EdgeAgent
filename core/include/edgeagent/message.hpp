#pragma once

#include <string>

namespace edgeagent {

enum class Role {
    System,
    User,
    Assistant,
    Tool
};

struct Message {
    Role role;
    std::string content;
    std::string name;

    Message()
        : role(Role::User) {}

    Message(Role role, const std::string& content)
        : role(role), content(content) {}

    Message(Role role, const std::string& content, const std::string& name)
        : role(role), content(content), name(name) {}
};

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
