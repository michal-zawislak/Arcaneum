include(Qt)

mz_add_layer(PREFIX arcaneum LAYER view_models)
mz_target_enable_coverage(arcaneum_view_models)

target_sources(arcaneum_view_models
    PRIVATE
        start_model.cpp
        start_model.hpp
)

target_include_directories(arcaneum_view_models PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

target_link_libraries(arcaneum_view_models
    PUBLIC
        arcaneum::application_use_cases
        Qt6::Core
)

qt_extract_metatypes(arcaneum_view_models)
