arcaneum_add_layer_tests(adapters_system
    ut_worker_runner.cpp
)

target_include_directories(arcaneum_adapters_system_tests PRIVATE "${PROJECT_SOURCE_DIR}/tests/support")
