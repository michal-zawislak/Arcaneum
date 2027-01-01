arcaneum_add_layer_tests(application_ports
    ut_manual_runner.cpp
    ut_memory_arcanum_store.cpp
)

target_include_directories(arcaneum_application_ports_tests PRIVATE "${PROJECT_SOURCE_DIR}/tests/support")
