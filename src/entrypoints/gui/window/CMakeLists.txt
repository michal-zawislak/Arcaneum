include(Qt)

mz_add_layer(PREFIX arcaneum LAYER window)
mz_target_enable_coverage(arcaneum_window)

qt_add_qml_module(arcaneum_window
    URI Arcaneum.Window
    SOURCES
        view_models_in_qml.hpp
    QML_FILES
        MainWindow.qml
)

target_include_directories(arcaneum_window PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

target_link_libraries(arcaneum_window
    PUBLIC
        arcaneum::renderer
        arcaneum::view_models
        Qt6::Quick
    INTERFACE
        arcaneum_windowplugin
)
