include(Qt)
include(../QtTests.cmake)

arcaneum_add_layer_tests(view_models ut_start_model.cpp)

target_include_directories(arcaneum_view_models_tests PRIVATE "${PROJECT_SOURCE_DIR}/tests/support")
