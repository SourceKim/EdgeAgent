# tests

测试预留目录。v0.1 暂无单元测试，验收用例由冒烟测试脚本自动验证：

```powershell
# Windows
powershell -ExecutionPolicy Bypass -File scripts\smoke_test.ps1
```

```bash
# macOS / Linux
./scripts/smoke_test.sh
```

## 计划

- v0.5 接入轻量级测试框架（候选：doctest / Catch2，header-only 内置于 `thirdparty/`）
- 优先覆盖：
  - `Memory` 消息裁剪逻辑
  - `ToolRegistry` 空指针注册、未知工具查找
  - `CalculatorTool` 非法表达式与除零
  - `ReactAgent` TOOL_CALL 解析与最大迭代保护

## 冒烟测试覆盖的用例

| 输入 | 期望输出包含 |
| --- | --- |
| `hello` | `Hello, I am EdgeAgent.` |
| `echo hi` | `hi` |
| `calc 1+2` | `3` |
| `calc 8/2` | `4` |
| `calc 1/0` | `Division by zero` |
| `calc abc` | `Invalid expression` |
