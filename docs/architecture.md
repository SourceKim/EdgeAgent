# 架构说明（Architecture）

## 目录结构

```text
EdgeAgent/
  CMakeLists.txt          # 顶层构建脚本
  README.md               # 英文 README
  README.zh-CN.md         # 中文 README

  apps/
    edgeagent_cli/        # 命令行程序入口

  core/                   # 核心 runtime（不依赖 provider 和具体工具）
    include/edgeagent/
      message.hpp         # Role / Message 基础消息类型
      message_json.hpp    # Message 的 JSON 序列化/反序列化
      tool.hpp            # Tool 接口与 ToolResult
      tool_registry.hpp   # 工具注册与查找
      memory.hpp          # 短期记忆（内存存储）
      llm_client.hpp      # LLM 抽象接口
      agent_context.hpp   # Agent 运行上下文
      react_agent.hpp     # 最小 ReAct 执行循环
    src/
      tool_registry.cpp
      memory.cpp
      react_agent.cpp
      message_json.cpp

  providers/
    mock/                 # Mock LLM（离线，用于测试 Agent Loop）
    ollama/               # Ollama provider（POST /api/chat）
    openai_compat/        # OpenAI-compatible provider（POST /v1/chat/completions）

  tools/                  # 内置工具（echo、calculator）

  docs/                   # 开发文档
  thirdparty/             # 第三方库（doctest、nlohmann/json、cpp-httplib）
  tests/                  # 单元测试（doctest + CTest）
```

## 分层设计

自底向上分层，上层只依赖下层，无循环依赖：

```text
edgeagent_cli        应用入口，组装所有组件
    │
ReactAgent           Agent 执行循环
    │
AgentContext         系统提示词 + LlmClient / ToolRegistry / Memory
    │
LlmClient (抽象)     实现: MockLlmClient / OllamaLlmClient / OpenAiCompatLlmClient
ToolRegistry         工具注册/查找/执行
Memory               短期记忆
    │
Message / Tool       基础数据类型（含 JSON 序列化）
```

依赖规则：

- `core` 不依赖 `providers` 和 `tools`，只定义 Agent Runtime 的基础能力
- `providers/mock` 与 `tools` 只依赖 `core`
- `apps/edgeagent_cli` 负责组装全部组件

## 构建产物

| 目标 | 类型 | 内容 |
| --- | --- | --- |
| `edgeagent_core` | 静态库 | core + providers/mock + tools |
| `edgeagent_cli` | 可执行程序 | 交互式命令行，链接 `edgeagent_core` |

## 相关文档

- 各类的职责与接口：[core_classes.md](core_classes.md)
- Agent 执行流程与工具调用协议：[agent_loop.md](agent_loop.md)
- 开发计划：[plans.md](plans.md)
