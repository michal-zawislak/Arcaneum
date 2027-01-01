find_package(glaze CONFIG REQUIRED)
set_property(TARGET glaze::glaze PROPERTY INTERFACE_COMPILE_OPTIONS "")

mz_add_layer(PREFIX arcaneum LAYER adapters_storage)
mz_target_enable_coverage(arcaneum_adapters_storage)

target_sources(arcaneum_adapters_storage
    PRIVATE
        files.cpp
        json_arcanum_store.cpp
    PUBLIC
        FILE_SET CXX_MODULES
        FILES
            adapters_storage.cppm
            files.cppm
            json_arcanum_store.cppm
)

target_link_libraries(arcaneum_adapters_storage
    PUBLIC
        arcaneum::application_ports
    PRIVATE
        glaze::glaze
)
