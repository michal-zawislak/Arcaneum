include(Qt)
include(../QtTests.cmake)
find_package(Qt6 REQUIRED COMPONENTS Test)

arcaneum_add_layer_tests(window ut_main_window.cpp)

target_include_directories(arcaneum_window_tests PRIVATE "${PROJECT_SOURCE_DIR}/tests/support")
target_link_libraries(arcaneum_window_tests PRIVATE Qt6::Test)
