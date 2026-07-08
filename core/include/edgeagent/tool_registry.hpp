#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "edgeagent/tool.hpp"

namespace edgeagent {

class ToolRegistry {
public:
    // Null tools and tools with an empty name are ignored.
    void registerTool(std::shared_ptr<Tool> tool);

    bool hasTool(const std::string& name) const;

    // Returns nullptr if the tool is not registered.
    std::shared_ptr<Tool> getTool(const std::string& name) const;

    // Returns a failed ToolResult if the tool does not exist or throws.
    ToolResult executeTool(
        const std::string& name,
        const std::string& input
    ) const;

    std::vector<std::string> listToolNames() const;

private:
    std::map<std::string, std::shared_ptr<Tool>> tools_;
};

} // namespace edgeagent
