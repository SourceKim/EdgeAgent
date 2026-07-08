#pragma once

#include <cstddef>
#include <vector>

#include "edgeagent/message.hpp"

namespace edgeagent {

// Short-term conversation memory, in-memory only (no persistence in v0.1).
// Keeps at most maxMessages entries; the oldest are dropped first.
class Memory {
public:
    // maxMessages caps the number of stored messages; 0 is treated as 1.
    explicit Memory(std::size_t maxMessages = 20);

    // Appends a message, evicting the oldest one(s) when over capacity.
    void addMessage(const Message& message);

    // Returns a copy of all stored messages, oldest first.
    std::vector<Message> messages() const;

    // Removes all stored messages.
    void clear();

private:
    // Maximum number of messages kept at any time (always >= 1).
    std::size_t maxMessages_;
    // Stored messages, oldest first.
    std::vector<Message> messages_;
};

} // namespace edgeagent
