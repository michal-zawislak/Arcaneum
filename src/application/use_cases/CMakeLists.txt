mz_add_layer(PREFIX arcaneum LAYER application_use_cases)
mz_target_enable_coverage(arcaneum_application_use_cases)

target_sources(arcaneum_application_use_cases
    PUBLIC
        FILE_SET CXX_MODULES
        FILES
            application_use_cases.cppm
            create_arcanum.cppm
            get_arcanum.cppm
            open_arcanum.cppm
)

target_link_libraries(arcaneum_application_use_cases
    PUBLIC
        arcaneum::application_ports
        arcaneum::domain
)
