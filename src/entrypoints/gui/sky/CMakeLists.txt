mz_add_layer(PREFIX arcaneum LAYER sky)
mz_target_enable_coverage(arcaneum_sky)

target_sources(arcaneum_sky
    PRIVATE
        crystal_shape.cpp
    PUBLIC
        FILE_SET CXX_MODULES
        FILES
            crystal_shape.cppm
            sky.cppm
)

target_link_libraries(arcaneum_sky PUBLIC arcaneum::domain)
