arcaneum_add_layer_tests(application
    ut_arcanum_session.cpp
    ut_create_arcanum.cpp
    ut_get_arcanum.cpp
    ut_open_arcanum.cpp
)

target_include_directories(arcaneum_application_tests PRIVATE "${PROJECT_SOURCE_DIR}/tests/support")
