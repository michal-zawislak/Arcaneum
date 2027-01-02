include(Qt)
include(../QtTests.cmake)
find_package(Qt6 REQUIRED COMPONENTS Test)

arcaneum_add_layer_tests(app ut_app.cpp)

target_compile_definitions(arcaneum_app_tests PRIVATE ARCANEUM_EXAMPLES="${PROJECT_SOURCE_DIR}/tests/examples")
target_link_libraries(arcaneum_app_tests PRIVATE Qt6::Test)
