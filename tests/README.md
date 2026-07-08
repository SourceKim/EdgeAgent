# tests

基于 [doctest](https://github.com/doctest/doctest) 的单元测试（vendored 于 `thirdparty/doctest/`），配合 CTest 运行。

## 运行方式

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

需要更详细的用例输出时可直接运行测试程序：

```bash
./build/tests/edgeagent_tests -s
```

## 测试文件

| 文件 | 覆盖内容 |
| --- | --- |
| `test_memory.cpp` | 消息顺序、超限裁剪、上限为 0 的边界、clear |
| `test_tool_registry.cpp` | 注册/查找、空指针注册、未知工具、异常转失败结果 |
| `test_calculator_tool.cpp` | 四则运算、小数/负数、空格容忍、除零、非法表达式 |
| `test_mock_llm_client.cpp` | echo/calc 规则匹配、取最后一条 user message |
| `test_react_agent.cpp` | 普通回复、工具调用闭环、工具失败、未知工具、非法 TOOL_CALL、迭代上限、组件缺失、memory 记录 |

## 新增测试

1. 在本目录创建 `test_<module>.cpp`，`#include "doctest.h"` 后编写 `TEST_CASE`
2. 把文件名加入 `tests/CMakeLists.txt` 的 `edgeagent_tests` 源文件列表
3. TDD 流程要求见根目录 [AGENTS.md](../AGENTS.md)

## 冒烟测试

端到端验收用例由脚本验证（也是 pre-commit 钩子的一部分）：

```powershell
# Windows
powershell -ExecutionPolicy Bypass -File scripts\smoke_test.ps1
```

```bash
# macOS / Linux
./scripts/smoke_test.sh
```
