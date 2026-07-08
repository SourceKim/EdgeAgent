add_executable(edgeagent_tests
    test_main.cpp
    test_memory.cpp
    test_tool_registry.cpp
    test_calculator_tool.cpp
    test_mock_llm_client.cpp
    test_react_agent.cpp
)

target_link_libraries(edgeagent_tests PRIVATE edgeagent_core)

target_include_directories(edgeagent_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../thirdparty/doctest
)

add_test(NAME edgeagent_tests COMMAND edgeagent_tests)
