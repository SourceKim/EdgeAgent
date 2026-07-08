# thirdparty

第三方库预留目录。v0.1 不引入任何第三方依赖。

## 计划接入

- **nlohmann/json**（v0.2）：用于工具的结构化参数（JSON Schema）以及与
  OpenAI-compatible API 的消息序列化。届时以 header-only 形式放入
  `thirdparty/nlohmann/json.hpp`，并在顶层 `CMakeLists.txt` 中添加
  include 路径。

## 原则

- 优先选择 header-only、许可证宽松（MIT/BSD/Apache-2.0）的库
- 以源码方式内置（vendoring），不依赖 vcpkg / Conan 等包管理器
- 每个库放在独立子目录，保留其 LICENSE 文件
