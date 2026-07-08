# thirdparty

第三方库目录，全部以源码 vendoring 方式内置。

## 已接入

- **doctest** v2.4.12（`doctest/doctest.h`，MIT）：header-only 单元测试框架，仅测试目标使用，不进入 `edgeagent_core`

## 计划接入

- **nlohmann/json**（v0.2）：用于工具的结构化参数（JSON Schema）以及与
  OpenAI-compatible API 的消息序列化。届时以 header-only 形式放入
  `thirdparty/nlohmann/json.hpp`，并在顶层 `CMakeLists.txt` 中添加
  include 路径。

## 原则

- 优先选择 header-only、许可证宽松（MIT/BSD/Apache-2.0）的库
- 以源码方式内置（vendoring），不依赖 vcpkg / Conan 等包管理器
- 每个库放在独立子目录，保留其 LICENSE 文件
