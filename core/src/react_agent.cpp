#include "edgeagent/react_agent.hpp"

#include <vector>

namespace edgeagent {

namespace {

const char kToolCallPrefix[] = "TOOL_CALL:";
const std::size_t kToolCallPrefixLen = sizeof(kToolCallPrefix) - 1;

bool isToolCall(const std::string& content) {
    return content.compare(0, kToolCallPrefixLen, kToolCallPrefix) == 0;
}

// Parses "TOOL_CALL:<tool_name>:<input>". Returns false if the payload is
// malformed (no second colon or empty tool name). The input part may
// legitimately contain colons; only the first colon after the tool name
// acts as a separator.
bool parseToolCall(
    const std::string& content,
    std::string& toolName,
    std::string& toolInput
) {
    const std::string payload = content.substr(kToolCallPrefixLen);
    const std::size_t sep = payload.find(':');
    if (sep == std::string::npos) {
        return false;
    }
    toolName = payload.substr(0, sep);
    toolInput = payload.substr(sep + 1);
    return !toolName.empty();
}

} // namespace

ReactAgent::ReactAgent(const AgentContext& context)
    : context_(context) {}

std::string ReactAgent::run(const std::string& userInput) {
    if (!context_.llmClient) {
        return "[error] No LLM client configured.";
    }
    if (!context_.toolRegistry) {
        return "[error] No tool registry configured.";
    }
    if (!context_.memory) {
        return "[error] No memory configured.";
    }

    context_.memory->addMessage(Message(Role::User, userInput));

    for (int iteration = 0; iteration < context_.maxIterations; ++iteration) {
        std::vector<Message> conversation;
        conversation.push_back(Message(Role::System, context_.systemPrompt));
        const std::vector<Message> history = context_.memory->messages();
        conversation.insert(conversation.end(), history.begin(), history.end());

        Message reply = context_.llmClient->chat(conversation);

        if (!isToolCall(reply.content)) {
            context_.memory->addMessage(reply);
            return reply.content;
        }

        std::string toolName;
        std::string toolInput;
        if (!parseToolCall(reply.content, toolName, toolInput)) {
            const std::string error =
                "[error] Malformed tool call from LLM: " + reply.content;
            context_.memory->addMessage(Message(Role::Assistant, error));
            return error;
        }

        context_.memory->addMessage(reply);

        ToolResult result = context_.toolRegistry->executeTool(toolName, toolInput);
        if (!result.success) {
            const std::string error = "[error] " + result.error;
            context_.memory->addMessage(Message(Role::Tool, error, toolName));
            return error;
        }

        context_.memory->addMessage(Message(Role::Tool, result.output, toolName));

        // v0.1: the mock LLM does not summarize tool results, so the tool
        // output is returned directly as the assistant answer.
        context_.memory->addMessage(Message(Role::Assistant, result.output));
        return result.output;
    }

    return "[error] Max iterations (" +
           std::to_string(context_.maxIterations) +
           ") reached without a final answer.";
}

} // namespace edgeagent
