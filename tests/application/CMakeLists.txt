arcaneum_add_layer_tests(application
    ut_arcanum_session.cpp
    ut_manual_runner.cpp
    ut_memory_arcanum_store.cpp
)

target_include_directories(arcaneum_application_tests PRIVATE "${PROJECT_SOURCE_DIR}/tests/support")
