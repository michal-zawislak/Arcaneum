include(Qt)

set_property(DIRECTORY PROPERTY LABELS qt)

if(WIN32)
    # Windows has no RPATH. Qt finds its plugins relative to its DLLs.
    set(CMAKE_TEST_LAUNCHER
        "${CMAKE_COMMAND};-E;env;--modify;PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>;--")
endif()

arcaneum_add_layer_tests(renderer ut_sky_item.cpp)

# --- Measurement of the speed, without a part in the package ---

add_executable(arcaneum_measure_sky measure_sky.cpp)
target_link_libraries(arcaneum_measure_sky PRIVATE arcaneum::renderer)

string(REPEAT "[^\n]+ pictures per second [^\n]+\n" 6 six_values)
add_test(NAME MeasureSky.EndsByItselfAndPrintsTheValues COMMAND arcaneum_measure_sky 0.1)
set_tests_properties(MeasureSky.EndsByItselfAndPrintsTheValues PROPERTIES
    PASS_REGULAR_EXPRESSION "Graphics device: [^\n]+\n${six_values}"
    FAIL_REGULAR_EXPRESSION "Sanitizer"
    TIMEOUT 300
)

add_custom_target(measure
    COMMAND ${CMAKE_TEST_LAUNCHER} "$<TARGET_FILE:arcaneum_measure_sky>"
    COMMENT "Measuring the speed of the sky. This takes 3 minutes."
    USES_TERMINAL
    VERBATIM
)
