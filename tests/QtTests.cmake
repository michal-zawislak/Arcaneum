# For a folder with tests that use Qt. Include it after Qt.cmake and before the tests.

set_property(DIRECTORY PROPERTY LABELS qt)

if(WIN32)
    # Windows has no RPATH. Qt finds its plugins relative to its DLLs.
    set(CMAKE_TEST_LAUNCHER
        "${CMAKE_COMMAND};-E;env;--modify;PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>;--")
endif()
