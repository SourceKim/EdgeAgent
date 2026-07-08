# EdgeAgent

[English](README.md) | 简体中文

> EdgeAgent 是一个轻量级、跨平台的 C++ Agent Runtime，面向桌面端与边缘智能应用。

EdgeAgent 采用**自底向上**的方式构建：从消息类型、工具系统、记忆、LLM 抽象到 Agent Loop 逐层构筑，优先保证一个清晰、稳定、可测试、可扩展的最小可运行版本，而不是一开始就做重量级框架。

## 核心特性

- **轻量级** — 纯 C++17 + 标准库实现，v0.1 零第三方依赖
- **跨平台** — 支持 Windows / macOS / Linux，不使用平台专属 API
- **模块化** — `core` / `providers` / `tools` / `apps` 分层，单向依赖，无循环引用
- **可扩展** — `LlmClient` 抽象接口，后续可接入 Ollama、OpenAI-compatible API
- **可测试** — 内置 `MockLlmClient`，无需网络即可验证完整 Agent Loop

## 快速开始

要求：CMake ≥ 3.14，支持 C++17 的编译器（MSVC 2017+ / GCC 7+ / Clang 5+ / MinGW-w64）。

```bash
cmake -S . -B build
cmake --build build
```

Windows 运行（MinGW Makefiles / Ninja 等单配置生成器）：

```powershell
.\build\apps\edgeagent_cli\edgeagent_cli.exe
```

Windows 运行（Visual Studio 多配置生成器）：

```powershell
.\build\apps\edgeagent_cli\Debug\edgeagent_cli.exe
```

macOS / Linux 运行：

```bash
./build/apps/edgeagent_cli/edgeagent_cli
```

> 不同 CMake 生成器的输出路径不完全一致。单配置生成器（Makefiles、Ninja）直接输出到 `build/apps/edgeagent_cli/`；多配置生成器（Visual Studio、Xcode）会附加 `Debug/` 或 `Release/` 子目录。找不到可执行文件时可在 `build` 目录下搜索 `edgeagent_cli`。

### 测试

运行单元测试（doctest + CTest）：

```bash
ctest --test-dir build --output-on-failure
```

每次 clone 后启用一次 pre-commit 钩子（构建、单元测试、冒烟测试全部通过才允许提交）：

```bash
git config core.hooksPath scripts/githooks
```

### 冒烟测试

构建完成后，一条命令验证全部验收用例：

```powershell
# Windows
powershell -ExecutionPolicy Bypass -File scripts\smoke_test.ps1
```

```bash
# macOS / Linux
./scripts/smoke_test.sh
```

## LLM Provider

CLI 默认使用离线 mock provider，可以通过参数接入真实 LLM 服务：

```bash
# 本地 Ollama
edgeagent_cli --provider ollama --model llama3.2

# 任意 OpenAI-compatible 服务（LM Studio、vLLM、llama.cpp server 等）
edgeagent_cli --provider openai --base-url http://localhost:8080 --model my-model
```

`openai` provider 的 API Key 通过环境变量 `EDGEAGENT_API_KEY` 传入。目前只支持 `http://` 端点（未编译 TLS）。

## 交互示例

```text
EdgeAgent CLI started.
Type 'exit' to quit.

> hello
Assistant: Hello, I am EdgeAgent.

> echo hi
Assistant: hi

> calc 1+2
Assistant: 3

> calc 1/0
Assistant: [error] Division by zero.

> exit
```

## 文档

| 文档 | 内容 |
| --- | --- |
| [docs/architecture.md](docs/architecture.md) | 目录结构与分层架构 |
| [docs/core_classes.md](docs/core_classes.md) | 核心类参考 |
| [docs/agent_loop.md](docs/agent_loop.md) | Agent 执行流程与工具调用协议 |
| [docs/plans.md](docs/plans.md) | Roadmap 与开发计划 |

## License

待定。
