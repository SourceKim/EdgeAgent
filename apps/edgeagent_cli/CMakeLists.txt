add_executable(edgeagent_cli
    main.cpp
)

target_link_libraries(edgeagent_cli PRIVATE edgeagent_core)
