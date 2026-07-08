# thirdparty

第三方库目录，全部以源码 vendoring 方式内置。

## 已接入

- **doctest** v2.4.12（`doctest/doctest.h`，MIT）：header-only 单元测试框架，仅测试目标使用，不进入 `edgeagent_core`
- **nlohmann/json** v3.12.0（`nlohmann/json.hpp`，MIT）：JSON 序列化，用于 `Message` 与 LLM API 的请求/响应
- **cpp-httplib** v0.18.3（`httplib/httplib.h`，MIT）：HTTP 客户端，用于 Ollama / OpenAI-compatible provider。未编译 OpenSSL，仅支持 `http://`（本地服务足够；HTTPS 留待后续）

## 原则

- 优先选择 header-only、许可证宽松（MIT/BSD/Apache-2.0）的库
- 以源码方式内置（vendoring），不依赖 vcpkg / Conan 等包管理器
- 每个库放在独立子目录，保留其 LICENSE 文件
