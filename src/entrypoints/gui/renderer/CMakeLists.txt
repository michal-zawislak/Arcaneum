include(Qt)

mz_add_layer(PREFIX arcaneum LAYER renderer)
mz_target_enable_coverage(arcaneum_renderer)

qt_add_qml_module(arcaneum_renderer
    URI Arcaneum.Renderer
    SOURCES
        crystal_faces.cpp
        crystal_faces.hpp
        sky_item.cpp
        sky_item.hpp
        sky_renderer.cpp
        sky_renderer.hpp
)

qt_add_shaders(arcaneum_renderer arcaneum_renderer_shaders
    PREFIX "/arcaneum/renderer"
    PRECOMPILE
    GLSL "330,300 es"
    FILES
        shaders/crystal.frag
        shaders/crystal.vert
)

target_include_directories(arcaneum_renderer PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

target_link_libraries(arcaneum_renderer
    PUBLIC
        Qt6::Quick
    PRIVATE
        Qt6::GuiPrivate
    INTERFACE
        arcaneum_rendererplugin
)
