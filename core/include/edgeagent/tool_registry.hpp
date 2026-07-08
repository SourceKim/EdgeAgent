#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "edgeagent/tool.hpp"

namespace edgeagent {

// Owns the set of tools available to an agent and dispatches execution
// requests to them by name. No global state; create one per agent setup.
class ToolRegistry {
public:
    // Adds a tool, keyed by tool->name(). Null tools and tools with an
    // empty name are silently ignored; re-registering a name replaces it.
    void registerTool(std::shared_ptr<Tool> tool);

    // Returns true when a tool with this name is registered.
    bool hasTool(const std::string& name) const;

    // Returns the tool with this name, or nullptr if not registered.
    std::shared_ptr<Tool> getTool(const std::string& name) const;

    // Executes the named tool with the given input. Returns a failed
    // ToolResult when the tool does not exist or throws an exception.
    ToolResult executeTool(
        const std::string& name,
        const std::string& input
    ) const;

    // Returns the names of all registered tools, sorted alphabetically.
    std::vector<std::string> listToolNames() const;

private:
    // Registered tools, keyed by tool name.
    std::map<std::string, std::shared_ptr<Tool>> tools_;
};

} // namespace edgeagent
