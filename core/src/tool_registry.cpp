#include "edgeagent/tool_registry.hpp"

#include <exception>

namespace edgeagent {

void ToolRegistry::registerTool(std::shared_ptr<Tool> tool) {
    if (!tool) {
        return;
    }
    const std::string toolName = tool->name();
    if (toolName.empty()) {
        return;
    }
    tools_[toolName] = tool;
}

bool ToolRegistry::hasTool(const std::string& name) const {
    return tools_.find(name) != tools_.end();
}

std::shared_ptr<Tool> ToolRegistry::getTool(const std::string& name) const {
    auto it = tools_.find(name);
    if (it == tools_.end()) {
        return nullptr;
    }
    return it->second;
}

ToolResult ToolRegistry::executeTool(
    const std::string& name,
    const std::string& input
) const {
    auto tool = getTool(name);
    if (!tool) {
        return ToolResult::fail("Tool not found: " + name);
    }
    try {
        return tool->execute(input);
    } catch (const std::exception& e) {
        return ToolResult::fail("Tool '" + name + "' threw an exception: " + e.what());
    } catch (...) {
        return ToolResult::fail("Tool '" + name + "' threw an unknown exception.");
    }
}

std::vector<std::string> ToolRegistry::listToolNames() const {
    std::vector<std::string> names;
    names.reserve(tools_.size());
    for (const auto& entry : tools_) {
        names.push_back(entry.first);
    }
    return names;
}

} // namespace edgeagent
