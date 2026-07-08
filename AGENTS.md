# EdgeAgent — Agent Instructions

EdgeAgent is a lightweight cross-platform C++ Agent Runtime for desktop and edge AI applications.

进一步了解项目请阅读：

- [docs/architecture.md](docs/architecture.md) — 目录结构与分层架构
- [docs/core_classes.md](docs/core_classes.md) — 核心类参考
- [docs/agent_loop.md](docs/agent_loop.md) — Agent 执行流程与工具调用协议
- [docs/plans.md](docs/plans.md) — 开发计划（任务看板）

## C++ 编码规范

- 语言标准为 **C++17**，禁止使用 C++20 特性：concepts、modules、coroutine、`std::format`、`std::span`
- 命名：类 `PascalCase`，函数 `camelCase`，文件 `snake_case`，统一命名空间 `edgeagent`
- 头文件一律使用 `#pragma once`
- 优先使用标准库；优先 `std::shared_ptr` / `std::unique_ptr`，不用裸 new/delete
- 禁止：全局变量、复杂宏、平台专属 API（POSIX-only / Win32-only）、复杂模板元编程、写死平台路径
- 每个类职责单一，避免过度抽象
- 注释只解释非显而易见的意图与取舍，不复述代码行为

## 架构约束

- 分层单向依赖，禁止循环依赖：
  - `core` 不依赖 `providers` 和 `tools`，只定义 Runtime 基础能力
  - `providers/*` 与 `tools/*` 只依赖 `core`
  - `apps/*` 负责组装全部组件
- 第三方库只能以源码 vendoring 方式放入 `thirdparty/`（优先 header-only、宽松许可证），不使用 vcpkg / Conan
- 跨平台优先级：Windows / macOS 优先，随后 Linux，最后嵌入式

## 工作流要求

- 每次修改代码后必须验证：

  ```bash
  cmake --build build
  ```

  然后运行冒烟测试（Windows 用 `scripts/smoke_test.ps1`，macOS/Linux 用 `scripts/smoke_test.sh`），全部用例通过才算完成
- 架构或类接口变更时，同步更新 `docs/architecture.md` / `docs/core_classes.md` / `docs/agent_loop.md`
- 完成 `docs/plans.md` 中的计划项后勾选对应条目
- README 为中英双语（`README.md` 英文 / `README.zh-CN.md` 中文），修改其一时同步另一份
- Git 提交保持小步：一个功能点一次提交，提交信息用简短英文祈使句（如 `add ollama provider`）
