mz_add_layer(PREFIX arcaneum LAYER application_ports)
mz_target_enable_coverage(arcaneum_application_ports)

target_sources(arcaneum_application_ports
    PUBLIC
        FILE_SET CXX_MODULES
        FILES
            application_ports.cppm
            arcanum_store.cppm
            background_runner.cppm
)

target_link_libraries(arcaneum_application_ports PUBLIC arcaneum::domain)
