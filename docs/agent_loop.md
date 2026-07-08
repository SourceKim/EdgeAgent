# Agent 执行流程（Agent Loop）

`ReactAgent::run` 处理一轮用户输入的完整流程。

## 工具调用协议

v0.1 使用固定的文本协议表示工具调用：

```text
TOOL_CALL:<tool_name>:<input>
```

例如 `TOOL_CALL:echo:hello`、`TOOL_CALL:calculator:1+2`。

解析规则：前缀 `TOOL_CALL:` 之后，第一个冒号前是工具名，之后的全部内容是工具输入（输入本身可以包含冒号）。

## 执行流程

```mermaid
flowchart TD
    userInput[用户输入] --> addUser[写入 Memory]
    addUser --> callLlm[调用 LlmClient.chat]
    callLlm --> isTool{"返回 TOOL_CALL: ?"}
    isTool -- 否 --> finalAnswer[直接作为回答返回]
    isTool -- 是 --> execTool[ToolRegistry 执行工具]
    execTool --> toolOk{成功?}
    toolOk -- 是 --> reply[工具结果写入 Memory 并作为回答返回]
    toolOk -- 否 --> toolErr["返回 [error] 错误信息"]
```

文字版：

1. 用户输入作为 user message 写入 Memory
2. 用 system prompt + Memory 中的历史消息调用 `LlmClient::chat`
3. 返回普通消息：直接作为最终回答
4. 返回 `TOOL_CALL:...`：解析工具名和输入，执行工具，结果写回 Memory 并作为回答返回

## 保护机制

- **迭代上限**：循环最多执行 `maxIterations` 次（默认 5），不会无限循环
- **明确错误**：工具不存在、工具执行失败、TOOL_CALL 格式非法时，都返回带 `[error]` 前缀的错误信息，不会崩溃

## v0.1 的简化

MockLlmClient 不会基于工具结果做总结，所以工具执行成功后直接把工具输出作为最终回答。接入真实 LLM（见 [plans.md](plans.md) v0.3）后，这一步会改为再调用一次 `chat` 让模型总结。
