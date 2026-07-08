#include "edgeagent/memory.hpp"

namespace edgeagent {

Memory::Memory(std::size_t maxMessages)
    : maxMessages_(maxMessages == 0 ? 1 : maxMessages) {}

void Memory::addMessage(const Message& message) {
    messages_.push_back(message);
    while (messages_.size() > maxMessages_) {
        messages_.erase(messages_.begin());
    }
}

std::vector<Message> Memory::messages() const {
    return messages_;
}

void Memory::clear() {
    messages_.clear();
}

} // namespace edgeagent
