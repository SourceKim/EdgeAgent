#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>

#include "edgeagent/agent_context.hpp"
#include "edgeagent/react_agent.hpp"

#include "mock_llm_client.hpp"
#include "ollama_llm_client.hpp"
#include "openai_compat_llm_client.hpp"
#include "echo_tool.hpp"
#include "calculator_tool.hpp"

namespace {

// Command line options controlling which LLM provider the CLI talks to.
struct CliOptions {
    std::string provider = "mock";  // mock | ollama | openai
    std::string model;              // provider default when empty
    std::string baseUrl;            // provider default when empty
    bool showHelp = false;
};

void printUsage() {
    std::cout <<
        "Usage: edgeagent_cli [options]\n"
        "\n"
        "Options:\n"
        "  --provider <mock|ollama|openai>  LLM provider (default: mock)\n"
        "  --model <name>                   model name (provider default if omitted)\n"
        "  --base-url <url>                 server base URL, e.g. http://localhost:11434\n"
        "  --help                           show this help\n"
        "\n"
        "Environment:\n"
        "  EDGEAGENT_API_KEY                bearer token for the openai provider\n";
}

// Parses argv; returns false on unknown or incomplete options.
bool parseArgs(int argc, char** argv, CliOptions& options) {
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") {
            options.showHelp = true;
            return true;
        }
        // All remaining options require a value.
        if (i + 1 >= argc) {
            std::cerr << "Missing value for option: " << arg << "\n";
            return false;
        }
        const std::string value = argv[++i];
        if (arg == "--provider") {
            options.provider = value;
        } else if (arg == "--model") {
            options.model = value;
        } else if (arg == "--base-url") {
            options.baseUrl = value;
        } else {
            std::cerr << "Unknown option: " << arg << "\n";
            return false;
        }
    }
    return true;
}

// Creates the LLM client selected on the command line; returns nullptr
// for unknown provider names.
std::shared_ptr<edgeagent::LlmClient> makeLlmClient(const CliOptions& options) {
    using namespace edgeagent;

    if (options.provider == "mock") {
        return std::make_shared<MockLlmClient>();
    }
    if (options.provider == "ollama") {
        OllamaConfig config;
        if (!options.baseUrl.empty()) config.baseUrl = options.baseUrl;
        if (!options.model.empty()) config.model = options.model;
        return std::make_shared<OllamaLlmClient>(config);
    }
    if (options.provider == "openai") {
        OpenAiCompatConfig config;
        if (!options.baseUrl.empty()) config.baseUrl = options.baseUrl;
        if (!options.model.empty()) config.model = options.model;
        const char* apiKey = std::getenv("EDGEAGENT_API_KEY");
        if (apiKey != nullptr) config.apiKey = apiKey;
        return std::make_shared<OpenAiCompatLlmClient>(config);
    }
    return nullptr;
}

// Builds a system prompt that teaches real LLMs the TOOL_CALL protocol
// and lists the registered tools. The mock provider simply ignores it.
std::string buildSystemPrompt(const edgeagent::ToolRegistry& registry) {
    std::string prompt =
        "You are EdgeAgent, a lightweight local C++ agent runtime.\n"
        "You can use tools. To call a tool, reply with EXACTLY one line:\n"
        "TOOL_CALL:<tool_name>:<input>\n"
        "Available tools:\n";
    for (const auto& name : registry.listToolNames()) {
        const auto tool = registry.getTool(name);
        prompt += "- " + name + ": " + tool->description() + "\n";
    }
    prompt += "For anything else, reply normally.";
    return prompt;
}

} // namespace

int main(int argc, char** argv) {
    using namespace edgeagent;

    CliOptions options;
    if (!parseArgs(argc, argv, options)) {
        printUsage();
        return 1;
    }
    if (options.showHelp) {
        printUsage();
        return 0;
    }

    auto llmClient = makeLlmClient(options);
    if (!llmClient) {
        std::cerr << "Unknown provider: " << options.provider << "\n";
        printUsage();
        return 1;
    }

    auto registry = std::make_shared<ToolRegistry>();
    registry->registerTool(std::make_shared<EchoTool>());
    registry->registerTool(std::make_shared<CalculatorTool>());

    AgentContext context;
    context.systemPrompt = buildSystemPrompt(*registry);
    context.llmClient = llmClient;
    context.toolRegistry = registry;
    context.memory = std::make_shared<Memory>();

    ReactAgent agent(context);

    std::cout << "EdgeAgent CLI started. (provider: " << options.provider << ")" << std::endl;
    std::cout << "Type 'exit' to quit." << std::endl;
    std::cout << std::endl;

    std::string line;
    while (true) {
        std::cout << "> " << std::flush;
        if (!std::getline(std::cin, line)) {
            break; // EOF (e.g. piped input ended)
        }
        if (line == "exit") {
            break;
        }
        if (line.empty()) {
            continue;
        }

        const std::string answer = agent.run(line);
        std::cout << "Assistant: " << answer << std::endl;
        std::cout << std::endl;
    }

    return 0;
}
