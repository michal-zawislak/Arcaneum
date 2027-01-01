add_subdirectory(ports)
add_subdirectory(use_cases)

mz_add_layer(PREFIX arcaneum LAYER application)
mz_target_enable_coverage(arcaneum_application)

target_sources(arcaneum_application
    PRIVATE
        interactors/create_arcanum.cpp
        interactors/open_arcanum.cpp
    PUBLIC
        FILE_SET CXX_MODULES
        FILES
            application.cppm
            interactors/create_arcanum.cppm
            interactors/get_arcanum.cppm
            interactors/open_arcanum.cppm
            services/arcanum_session.cppm
)

target_link_libraries(arcaneum_application
    PUBLIC
        arcaneum::application_ports
        arcaneum::application_use_cases
        arcaneum::domain
)
