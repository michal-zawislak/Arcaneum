mz_add_layer(PREFIX arcaneum LAYER domain)
mz_target_enable_coverage(arcaneum_domain)

target_sources(arcaneum_domain
    PRIVATE
        folder_name.cpp
        title.cpp
    PUBLIC
        FILE_SET CXX_MODULES
        FILES
            arcanum.cppm
            domain.cppm
            folder_name.cppm
            marks.cppm
            shard_kind.cppm
            title.cppm
)
