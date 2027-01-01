mz_add_layer(PREFIX arcaneum LAYER application)
mz_target_enable_coverage(arcaneum_application)

target_sources(arcaneum_application
    PUBLIC
        FILE_SET CXX_MODULES
        FILES
            application.cppm
            ports/arcanum_store.cppm
            ports/background_runner.cppm
            services/arcanum_session.cppm
)

target_link_libraries(arcaneum_application PUBLIC arcaneum::domain)
