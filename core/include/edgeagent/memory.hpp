#pragma once

#include <cstddef>
#include <vector>

#include "edgeagent/message.hpp"

namespace edgeagent {

// Simple in-memory short-term memory. When the number of stored messages
// exceeds maxMessages, the oldest messages are dropped.
class Memory {
public:
    explicit Memory(std::size_t maxMessages = 20);

    void addMessage(const Message& message);

    std::vector<Message> messages() const;

    void clear();

private:
    std::size_t maxMessages_;
    std::vector<Message> messages_;
};

} // namespace edgeagent
