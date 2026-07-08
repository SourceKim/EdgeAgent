# 开发计划（Plans / Roadmap）

## 设计原则

- 自底向上：每一层稳定后再构建上一层，上层只依赖下层，不出现循环依赖
- 最小依赖：优先标准库；第三方库以源码 vendoring 方式放入 `thirdparty/`，不依赖 vcpkg / Conan
- 跨平台优先级：Windows / macOS 优先保证稳定编译运行，随后是 Linux，最后是嵌入式/边缘设备
- 语言标准：C++17，不使用 C++20 特性（concepts / modules / coroutine / std::format / std::span）

## v0.1（已完成）

最小可运行版本：

- [x] 基础类型层：`Message`、`Role`、`ToolResult`
- [x] 工具系统：`Tool` 接口、`ToolRegistry`、`EchoTool`、`CalculatorTool`
- [x] 短期记忆：`Memory`（内存存储，超限裁剪）
- [x] LLM 抽象：`LlmClient` 接口 + `MockLlmClient`（离线规则匹配）
- [x] Agent Loop：`ReactAgent`（`TOOL_CALL:<tool_name>:<input>` 文本协议、最大迭代保护）
- [x] `edgeagent_cli` 交互式命令行
- [x] CMake 构建（`edgeagent_core` 静态库 + `edgeagent_cli`），Windows MinGW 验证通过
- [x] 测试体系：doctest 单元测试 + CTest、冒烟测试脚本、pre-commit 钩子（原计划 v0.5，提前完成）
- [x] 工程规范：`AGENTS.md`（TDD 流程、注释规范、架构约束）

## v0.2 — JSON 接入

- [x] 接入 `nlohmann/json`（header-only，放入 `thirdparty/nlohmann/`）
- [x] `Message` 支持序列化/反序列化（`message_json.hpp`），为对接真实 API 做准备
- [ ] 工具参数从纯字符串升级为 JSON，`Tool` 增加参数 schema 描述（推迟到 v0.4，与原生 tool calling 一起做）

## v0.3 — 真实 LLM Provider

- [x] 轻量级跨平台 HTTP 客户端（cpp-httplib，header-only，放入 `thirdparty/httplib/`）
- [x] `providers/ollama`：对接本地 Ollama（`POST /api/chat`）
- [x] `providers/openai_compat`：对接 OpenAI-compatible API（`POST /v1/chat/completions`，API Key 走 `EDGEAGENT_API_KEY` 环境变量）
- [x] Provider 选择机制：CLI 参数 `--provider mock|ollama|openai`、`--model`、`--base-url`
- [ ] HTTPS 支持（需要 OpenSSL，目前仅 `http://` 本地服务）

## v0.4 — 接口能力扩展

- [ ] `chatWithTools`：原生 tool calling（替代 v0.1 的 TOOL_CALL 文本协议）
- [ ] `streamChat`：基于回调的流式输出
- [ ] `structuredOutput`：schema 约束的结构化输出
- [ ] Agent Loop 支持"工具结果 → LLM 总结"的完整 ReAct 闭环

## v0.5 — 测试体系（已提前完成）

- [x] 接入 doctest（header-only，vendored 于 `thirdparty/doctest/`）
- [x] 单元测试覆盖：
  - `Memory` 消息裁剪逻辑
  - `ToolRegistry` 空指针注册、未知工具查找、异常捕获
  - `CalculatorTool` 非法表达式与除零
  - `ReactAgent` TOOL_CALL 解析与最大迭代保护
- [x] CTest 集成 + pre-commit 钩子强制测试通过才能提交

## 后续方向

- Linux CI（GitHub Actions：Windows / macOS / Linux 三平台矩阵构建）
- 移动端适配（Android / iOS）：
  - `extern "C"` 的 C ABI 封装层，供 JNI（Kotlin）与 Swift 桥接调用
  - HTTP 传输抽象为接口，移动端注入平台网络栈（OkHttp / URLSession），桌面端继续用 cpp-httplib
  - 交叉编译验证：Android NDK toolchain、iOS `CMAKE_SYSTEM_NAME=iOS`
- 嵌入式 / 边缘设备适配（交叉编译、裁剪内存占用）
- 持久化记忆（文件 / SQLite）与记忆检索
- 多工具并行调用、多 Agent 协作
- 插件式工具加载（动态库）
