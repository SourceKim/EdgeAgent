#include "edgeagent/message_json.hpp"

namespace edgeagent {

Role roleFromString(const std::string& role) {
    if (role == "system") {
        return Role::System;
    }
    if (role == "assistant") {
        return Role::Assistant;
    }
    if (role == "tool") {
        return Role::Tool;
    }
    return Role::User;
}

nlohmann::json messageToJson(const Message& message) {
    nlohmann::json json;
    json["role"] = roleToString(message.role);
    json["content"] = message.content;
    if (!message.name.empty()) {
        json["name"] = message.name;
    }
    return json;
}

Message messageFromJson(const nlohmann::json& json) {
    Message message;
    message.role = roleFromString(json.value("role", "user"));
    message.content = json.value("content", "");
    message.name = json.value("name", "");
    return message;
}

nlohmann::json messagesToJson(const std::vector<Message>& messages) {
    nlohmann::json array = nlohmann::json::array();
    for (const auto& message : messages) {
        array.push_back(messageToJson(message));
    }
    return array;
}

std::vector<Message> messagesFromJson(const nlohmann::json& json) {
    std::vector<Message> messages;
    messages.reserve(json.size());
    for (const auto& item : json) {
        messages.push_back(messageFromJson(item));
    }
    return messages;
}

} // namespace edgeagent
