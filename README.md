# EdgeAgent

English | [简体中文](README.zh-CN.md)

> EdgeAgent is a lightweight cross-platform C++ Agent Runtime for desktop and edge AI applications.

EdgeAgent is built **bottom-up**: message types, tool system, memory, LLM abstraction and the agent loop are constructed layer by layer, starting from a minimal, stable, testable and extensible runtime instead of a heavyweight framework.

## Features

- **Lightweight** — pure C++17 and the standard library, zero third-party dependencies in v0.1
- **Cross-platform** — Windows / macOS / Linux, no platform-specific APIs
- **Modular** — `core` / `providers` / `tools` / `apps` layers with one-way dependencies
- **Extensible** — abstract `LlmClient` interface, ready for Ollama or OpenAI-compatible APIs
- **Testable** — built-in `MockLlmClient` exercises the full agent loop offline

## Quick Start

Requirements: CMake ≥ 3.14 and a C++17 compiler (MSVC 2017+ / GCC 7+ / Clang 5+ / MinGW-w64).

```bash
cmake -S . -B build
cmake --build build
```

Run on Windows (single-config generators such as MinGW Makefiles / Ninja):

```powershell
.\build\apps\edgeagent_cli\edgeagent_cli.exe
```

Run on Windows (Visual Studio multi-config generators):

```powershell
.\build\apps\edgeagent_cli\Debug\edgeagent_cli.exe
```

Run on macOS / Linux:

```bash
./build/apps/edgeagent_cli/edgeagent_cli
```

> Output paths differ between CMake generators. Single-config generators (Makefiles, Ninja) write directly to `build/apps/edgeagent_cli/`, while multi-config generators (Visual Studio, Xcode) add a `Debug/` or `Release/` subdirectory. If in doubt, search for `edgeagent_cli` inside `build/`.

### Tests

Run the unit tests (doctest + CTest):

```bash
ctest --test-dir build --output-on-failure
```

Enable the pre-commit hook once per clone (blocks commits unless build, unit tests and smoke test all pass):

```bash
git config core.hooksPath scripts/githooks
```

### Smoke Test

After building, verify all acceptance cases in one command:

```powershell
# Windows
powershell -ExecutionPolicy Bypass -File scripts\smoke_test.ps1
```

```bash
# macOS / Linux
./scripts/smoke_test.sh
```

## LLM Providers

The CLI defaults to the offline mock provider. Point it at a real LLM server with:

```bash
# Local Ollama
edgeagent_cli --provider ollama --model llama3.2

# Any OpenAI-compatible server (LM Studio, vLLM, llama.cpp server, ...)
edgeagent_cli --provider openai --base-url http://localhost:8080 --model my-model
```

Set `EDGEAGENT_API_KEY` in the environment to send a bearer token with the `openai` provider. Only `http://` endpoints are supported for now (no TLS build).

## Example Session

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

## Documentation

| Document | Description |
| --- | --- |
| [docs/architecture.md](docs/architecture.md) | Directory layout and layered architecture |
| [docs/core_classes.md](docs/core_classes.md) | Core classes reference |
| [docs/agent_loop.md](docs/agent_loop.md) | Agent execution flow and tool-call protocol |
| [docs/plans.md](docs/plans.md) | Roadmap and development plans |

## License

TBD.
