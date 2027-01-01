include(Qt)

set_property(DIRECTORY PROPERTY LABELS qt)

if(WIN32)
    # Windows has no RPATH. Qt finds its plugins relative to its DLLs.
    set(CMAKE_TEST_LAUNCHER
        "${CMAKE_COMMAND};-E;env;--modify;PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>;--")
endif()

arcaneum_add_layer_tests(renderer ut_sky_item.cpp)
