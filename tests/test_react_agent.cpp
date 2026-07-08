#include "doctest.h"

#include "edgeagent/react_agent.hpp"
#include "mock_llm_client.hpp"
#include "echo_tool.hpp"
#include "calculator_tool.hpp"

using namespace edgeagent;

namespace {

// Stub LLM returning a fixed reply, for driving specific agent paths.
class FixedReplyLlm : public LlmClient {
public:
    explicit FixedReplyLlm(const std::string& reply) : reply_(reply) {}
    Message chat(const std::vector<Message>&) override {
        return Message(Role::Assistant, reply_);
    }
private:
    std::string reply_;
};

AgentContext makeContext(std::shared_ptr<LlmClient> llm) {
    AgentContext context;
    context.llmClient = llm;
    context.toolRegistry = std::make_shared<ToolRegistry>();
    context.toolRegistry->registerTool(std::make_shared<EchoTool>());
    context.toolRegistry->registerTool(std::make_shared<CalculatorTool>());
    context.memory = std::make_shared<Memory>();
    return context;
}

} // namespace

TEST_CASE("ReactAgent returns plain assistant replies") {
    ReactAgent agent(makeContext(std::make_shared<MockLlmClient>()));
    CHECK(agent.run("hello") == "Hello, I am EdgeAgent.");
}

TEST_CASE("ReactAgent executes tool calls end to end") {
    ReactAgent agent(makeContext(std::make_shared<MockLlmClient>()));
    CHECK(agent.run("echo hi") == "hi");
    CHECK(agent.run("calc 1+2") == "3");
}

TEST_CASE("ReactAgent reports tool failures") {
    ReactAgent agent(makeContext(std::make_shared<MockLlmClient>()));
    const std::string answer = agent.run("calc 1/0");
    CHECK(answer.find("[error]") != std::string::npos);
    CHECK(answer.find("Division by zero") != std::string::npos);
}

TEST_CASE("ReactAgent reports unknown tools") {
    auto llm = std::make_shared<FixedReplyLlm>("TOOL_CALL:missing:input");
    ReactAgent agent(makeContext(llm));
    const std::string answer = agent.run("anything");
    CHECK(answer.find("Tool not found") != std::string::npos);
}

TEST_CASE("ReactAgent reports malformed tool calls") {
    auto llm = std::make_shared<FixedReplyLlm>("TOOL_CALL:no-second-colon");
    ReactAgent agent(makeContext(llm));
    const std::string answer = agent.run("anything");
    CHECK(answer.find("Malformed tool call") != std::string::npos);
}

TEST_CASE("ReactAgent enforces the iteration limit") {
    AgentContext context = makeContext(std::make_shared<MockLlmClient>());
    context.maxIterations = 0;
    ReactAgent agent(context);
    const std::string answer = agent.run("hello");
    CHECK(answer.find("Max iterations") != std::string::npos);
}

TEST_CASE("ReactAgent reports missing components instead of crashing") {
    AgentContext context;  // no llm / registry / memory injected
    ReactAgent agent(context);
    CHECK(agent.run("hello").find("[error]") != std::string::npos);
}

TEST_CASE("ReactAgent keeps conversation history in memory") {
    AgentContext context = makeContext(std::make_shared<MockLlmClient>());
    ReactAgent agent(context);
    agent.run("echo hi");

    const auto messages = context.memory->messages();
    // user + tool-call assistant + tool result + final assistant
    REQUIRE(messages.size() == 4);
    CHECK(messages[0].role == Role::User);
    CHECK(messages[2].role == Role::Tool);
    CHECK(messages[2].name == "echo");
    CHECK(messages[3].role == Role::Assistant);
}
