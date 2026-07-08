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

## 注释规范

- 注释使用英文
- 每个类的定义处用注释简述该类的职责（一到三行）
- 头文件中每个公开方法都要有注释：说明行为、参数含义、返回值与错误语义中非显而易见的部分
- 头文件中每个成员变量都要有简短注释说明用途
- 实现文件（.cpp）中的注释只解释非显而易见的意图与取舍，不复述代码行为

## 架构约束

- 分层单向依赖，禁止循环依赖：
  - `core` 不依赖 `providers` 和 `tools`，只定义 Runtime 基础能力
  - `providers/*` 与 `tools/*` 只依赖 `core`
  - `apps/*` 负责组装全部组件
- 第三方库只能以源码 vendoring 方式放入 `thirdparty/`（优先 header-only、宽松许可证），不使用 vcpkg / Conan
- 跨平台优先级：Windows / macOS 优先，随后 Linux，最后嵌入式

## 工作流要求（TDD）

采用测试驱动开发，每个功能按以下顺序进行：

1. **先写测试**：在 `tests/` 中为新功能或 bug 修复编写 doctest 用例（新建 `test_*.cpp` 时同步加入 `tests/CMakeLists.txt`），先确认测试失败
2. **再写实现**：编写最小实现让测试通过
3. **完整验证**（每次改完代码必须执行，全绿才算完成）：

   ```bash
   cmake --build build
   ctest --test-dir build --output-on-failure
   ```

   然后运行冒烟测试：Windows 用 `scripts/smoke_test.ps1`，macOS/Linux 用 `scripts/smoke_test.sh`
4. **测试通过才提交**：仓库配置了 pre-commit 钩子（`scripts/githooks/pre-commit`），构建、单元测试、冒烟测试任一失败都会阻止提交；禁止用 `--no-verify` 绕过。新 clone 后需启用一次：

   ```bash
   git config core.hooksPath scripts/githooks
   ```

其他要求：

- 架构或类接口变更时，同步更新 `docs/architecture.md` / `docs/core_classes.md` / `docs/agent_loop.md`
- 完成 `docs/plans.md` 中的计划项后勾选对应条目
- README 为中英双语（`README.md` 英文 / `README.zh-CN.md` 中文），修改其一时同步另一份
- Git 提交保持小步：一个功能点一次提交，提交信息用简短英文祈使句（如 `add ollama provider`）
