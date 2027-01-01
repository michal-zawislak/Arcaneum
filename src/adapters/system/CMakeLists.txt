mz_add_layer(PREFIX arcaneum LAYER adapters_system)
mz_target_enable_coverage(arcaneum_adapters_system)

target_sources(arcaneum_adapters_system
    PRIVATE
        worker_runner.cpp
    PUBLIC
        FILE_SET CXX_MODULES
        FILES
            adapters_system.cppm
            worker_runner.cppm
)

target_link_libraries(arcaneum_adapters_system PUBLIC arcaneum::application_ports)
