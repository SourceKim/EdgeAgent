# 核心类（Core Classes）

所有类型都在 `edgeagent` 命名空间中。一览：

| 类 | 位置 | 职责 |
| --- | --- | --- |
| `Message` / `Role` | `core/include/edgeagent/message.hpp` | 消息结构 |
| `message_json` 函数 | `core/include/edgeagent/message_json.hpp` | Message 的 JSON 序列化 |
| `ToolResult` / `Tool` | `core/include/edgeagent/tool.hpp` | 工具结果与工具接口 |
| `ToolRegistry` | `core/include/edgeagent/tool_registry.hpp` | 工具注册与执行 |
| `Memory` | `core/include/edgeagent/memory.hpp` | 短期记忆 |
| `LlmClient` | `core/include/edgeagent/llm_client.hpp` | LLM 抽象接口 |
| `AgentContext` | `core/include/edgeagent/agent_context.hpp` | Agent 运行上下文 |
| `ReactAgent` | `core/include/edgeagent/react_agent.hpp` | Agent 执行循环 |
| `MockLlmClient` | `providers/mock/` | 离线 Mock LLM |
| `OllamaLlmClient` | `providers/ollama/` | Ollama API 客户端 |
| `OpenAiCompatLlmClient` | `providers/openai_compat/` | OpenAI-compatible API 客户端 |
| `EchoTool` / `CalculatorTool` | `tools/` | 内置工具 |

## Message / Role

Agent、LLM、Tool 之间传递的统一消息。

```cpp
enum class Role { System, User, Assistant, Tool };

struct Message {
    Role role;
    std::string content;
    std::string name;   // Tool 消息记录工具名，其余为空
};
```

## message_json 序列化函数

`Message` 与 JSON 的互转，使用 Ollama / OpenAI 共同的 wire 格式 `{"role","content","name"?}`：

```cpp
Role roleFromString(const std::string& role);            // 未知角色回退为 User
nlohmann::json messageToJson(const Message& message);    // name 为空时不输出
Message messageFromJson(const nlohmann::json& json);     // 缺字段取默认值
nlohmann::json messagesToJson(const std::vector<Message>& messages);
std::vector<Message> messagesFromJson(const nlohmann::json& json);
```

## ToolResult / Tool

`ToolResult` 表示工具执行结果，用静态工厂构造：`ToolResult::ok(output)` / `ToolResult::fail(error)`。

`Tool` 是所有工具的基类：

```cpp
class Tool {
public:
    virtual std::string name() const = 0;
    virtual std::string description() const = 0;
    virtual ToolResult execute(const std::string& input) = 0;
};
```

v0.1 的工具输入是纯字符串，后续升级为结构化参数（见 [plans.md](plans.md)）。

## ToolRegistry

注册、查找、执行工具，内部是 `std::map<std::string, std::shared_ptr<Tool>>`。

- 注册空指针会被忽略，不会崩溃
- 执行不存在的工具返回 `Tool not found` 错误
- 工具抛出的异常会被捕获，转为失败的 `ToolResult`

## Memory

短期记忆，纯内存存储。默认最多保留 20 条消息，超出时丢弃最早的消息。

```cpp
Memory memory(20);
memory.addMessage(msg);
memory.messages();   // 拷贝返回全部消息
memory.clear();
```

## LlmClient

LLM 抽象接口，`core` 只依赖它，不依赖具体 provider：

```cpp
class LlmClient {
public:
    virtual Message chat(const std::vector<Message>& messages) = 0;
};
```

v0.1 只有 `chat`；`chatWithTools`、`streamChat`、`structuredOutput` 是后续扩展点。

## AgentContext

Agent 运行需要的全部东西，由调用方组装注入：

```cpp
AgentContext ctx;                 // systemPrompt 和 maxIterations(=5) 有默认值
ctx.llmClient = ...;
ctx.toolRegistry = ...;
ctx.memory = ...;
```

## ReactAgent

最小 ReAct 执行循环，一个入口：

```cpp
ReactAgent agent(ctx);
std::string answer = agent.run("calc 1+2");   // "3"
```

执行流程见 [agent_loop.md](agent_loop.md)。

## MockLlmClient

离线 Mock LLM，不访问网络，按最后一条用户消息做规则匹配：

| 用户输入 | 返回 |
| --- | --- |
| 含 `echo <text>` | `TOOL_CALL:echo:<text>` |
| 含 `calc <expr>` | `TOOL_CALL:calculator:<expr>` |
| 其他 | `Hello, I am EdgeAgent.` |

## OllamaLlmClient / OpenAiCompatLlmClient

真实 LLM provider，基于 cpp-httplib（HTTP）+ nlohmann/json：

- `OllamaLlmClient`（`providers/ollama/`）：`POST <baseUrl>/api/chat`，非流式；配置项 `OllamaConfig{baseUrl, model, readTimeoutSeconds}`，默认 `http://localhost:11434` + `llama3.2`
- `OpenAiCompatLlmClient`（`providers/openai_compat/`）：`POST <baseUrl>/v1/chat/completions`；配置项 `OpenAiCompatConfig` 额外含 `apiKey`（发送 `Authorization: Bearer`）

共同设计：

- 请求构建（`buildChatRequestBody`）与响应解析（`parseChatResponseBody`）是公开静态方法，无需服务器即可单元测试
- 网络失败、HTTP 非 200、API 错误、JSON 非法均返回带 `[error]` 前缀的 assistant 消息，不抛异常
- 未编译 TLS，只支持 `http://`（本地 Ollama / LM Studio / vLLM 足够）

## 内置工具

- **EchoTool**（`echo`）：输入什么，返回什么
- **CalculatorTool**（`calculator`）：计算单个二元表达式（`1+2`、`8/2`），支持整数、小数、负数；除零和非法表达式返回明确错误；无括号、无优先级（v0.1 设计如此）
