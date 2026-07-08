#pragma once

#include <vector>

#include "nlohmann/json.hpp"

#include "edgeagent/message.hpp"

namespace edgeagent {

// JSON (de)serialization for Message, using the wire format shared by
// Ollama and OpenAI-compatible chat APIs:
//   {"role": "user", "content": "...", "name": "..."?}

// Parses a wire role name, e.g. "user" -> Role::User. Unknown names fall
// back to Role::User.
Role roleFromString(const std::string& role);

// Serializes one message; "name" is emitted only when non-empty.
nlohmann::json messageToJson(const Message& message);

// Parses one message object. Missing fields default to Role::User and
// empty strings; throws nlohmann::json exceptions on wrong field types.
Message messageFromJson(const nlohmann::json& json);

// Serializes a conversation to a JSON array, preserving order.
nlohmann::json messagesToJson(const std::vector<Message>& messages);

// Parses a JSON array of message objects, preserving order.
std::vector<Message> messagesFromJson(const nlohmann::json& json);

} // namespace edgeagent
