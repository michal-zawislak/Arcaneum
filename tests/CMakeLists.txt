find_package(GTest CONFIG REQUIRED)
include(GoogleTest)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")

# arcaneum_add_layer_tests(<layer> <source>...)
#
# One test program for each layer, which links only this layer. So the tests also prove that the layer
# does not need more than its permitted dependencies.
function(arcaneum_add_layer_tests layer)
    set(name arcaneum_${layer}_tests)
    add_executable(${name} ${ARGN})
    target_link_libraries(${name} PRIVATE arcaneum::${layer} GTest::gtest_main)

    if(MSVC)
        # The macro TEST compares two constants, and the code analysis of MSVC warns about each test.
        set_source_files_properties(${ARGN} PROPERTIES COMPILE_OPTIONS /wd6326)
    endif()

    # The coverage tool of MSVC can slow down the start of a program to more than the default of 5 seconds.
    gtest_discover_tests(${name} DISCOVERY_MODE PRE_TEST DISCOVERY_TIMEOUT 60)
endfunction()

add_subdirectory(domain)
add_subdirectory(application_ports)
add_subdirectory(application)
add_subdirectory(adapters_storage)
add_subdirectory(adapters_system)
add_subdirectory(renderer)
add_subdirectory(sky)
add_subdirectory(view_models)
add_subdirectory(window)
add_subdirectory(app)

cmake_path(GET PROJECT_BINARY_DIR FILENAME build_tree)
mz_add_coverage_report_target(coverage
    TARGETS
        arcaneum_domain_tests
        arcaneum_application_ports_tests
        arcaneum_application_tests
        arcaneum_adapters_storage_tests
        arcaneum_adapters_system_tests
        arcaneum_measure_sky
        arcaneum_renderer_tests
        arcaneum_sky_tests
        arcaneum_view_models_tests
        arcaneum_window_tests
        arcaneum_app_tests
    TEST_COMMAND
        "${CMAKE_CTEST_COMMAND}" -C Coverage --output-on-failure --parallel 8
    EXCLUDE
        "(^|.*[/\\\\])tests[/\\\\]"
        "(^|.*[/\\\\])${build_tree}[/\\\\]"
        "(^|.*[/\\\\])vcpkg[^/\\\\]*[/\\\\]"
)
