cmake_minimum_required(VERSION 3.14)

project(EdgeAgent
    VERSION 0.1.0
    DESCRIPTION "Lightweight cross-platform C++ Agent Runtime"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---------------------------------------------------------------------------
# edgeagent_core: core runtime + mock provider + built-in tools
# (v0.1 ships as a single static library; directories stay separated so the
# modules can be split into their own targets later.)
# ---------------------------------------------------------------------------
add_library(edgeagent_core STATIC
    core/src/tool_registry.cpp
    core/src/memory.cpp
    core/src/react_agent.cpp
    core/src/message_json.cpp
    providers/mock/mock_llm_client.cpp
    providers/ollama/ollama_llm_client.cpp
    providers/openai_compat/openai_compat_llm_client.cpp
    tools/echo_tool.cpp
    tools/calculator_tool.cpp
)

target_include_directories(edgeagent_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/core/include
    ${CMAKE_CURRENT_SOURCE_DIR}/providers/mock
    ${CMAKE_CURRENT_SOURCE_DIR}/providers/ollama
    ${CMAKE_CURRENT_SOURCE_DIR}/providers/openai_compat
    ${CMAKE_CURRENT_SOURCE_DIR}/tools
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty
)

# cpp-httplib needs the Windows socket library.
if(WIN32)
    target_link_libraries(edgeagent_core PUBLIC ws2_32)
endif()

if(MSVC)
    target_compile_options(edgeagent_core PRIVATE /W4)
else()
    target_compile_options(edgeagent_core PRIVATE -Wall -Wextra)
endif()

# Statically link the MinGW runtime so binaries are self-contained and do
# not depend on which libstdc++/libgcc DLLs happen to be on PATH.
if(MINGW)
    target_link_options(edgeagent_core PUBLIC -static)
endif()

# ---------------------------------------------------------------------------
# edgeagent_cli: interactive command line application
# ---------------------------------------------------------------------------
add_subdirectory(apps/edgeagent_cli)

# ---------------------------------------------------------------------------
# edgeagent_tests: doctest-based unit tests (run with: ctest --test-dir build)
# ---------------------------------------------------------------------------
enable_testing()
add_subdirectory(tests)
