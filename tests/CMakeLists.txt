# Test sources mirror the module layout: core/, providers/, tools/.
add_executable(edgeagent_tests
    test_main.cpp
    core/test_memory.cpp
    core/test_tool_registry.cpp
    core/test_react_agent.cpp
    core/test_message_json.cpp
    providers/test_mock_llm_client.cpp
    providers/test_ollama_llm_client.cpp
    providers/test_openai_compat_llm_client.cpp
    tools/test_echo_tool.cpp
    tools/test_calculator_tool.cpp
)

target_link_libraries(edgeagent_tests PRIVATE edgeagent_core)

target_include_directories(edgeagent_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../thirdparty/doctest
)

add_test(NAME edgeagent_tests COMMAND edgeagent_tests)
