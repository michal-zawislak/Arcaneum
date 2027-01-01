arcaneum_add_layer_tests(adapters_storage
    ut_files.cpp
    ut_json_arcanum_store.cpp
)

target_compile_definitions(arcaneum_adapters_storage_tests
    PRIVATE
        ARCANEUM_EXAMPLES="${PROJECT_SOURCE_DIR}/tests/examples"
)
target_include_directories(arcaneum_adapters_storage_tests PRIVATE "${PROJECT_SOURCE_DIR}/tests/support")
