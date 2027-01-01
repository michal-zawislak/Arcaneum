mz_add_layer(PREFIX arcaneum LAYER domain)
mz_target_enable_coverage(arcaneum_domain)

target_sources(arcaneum_domain
    PRIVATE
        title.cpp
    PUBLIC
        FILE_SET CXX_MODULES
        FILES
            domain.cppm
            title.cppm
)
