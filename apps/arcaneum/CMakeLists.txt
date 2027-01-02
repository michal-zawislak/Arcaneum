include(Qt)

# --- Everything of the app except main, so that a test can start it ---

mz_add_layer(PREFIX arcaneum LAYER app)
mz_target_enable_coverage(arcaneum_app)

target_sources(arcaneum_app
    PRIVATE
        app.cpp
        app.hpp
)

target_include_directories(arcaneum_app PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

target_link_libraries(arcaneum_app
    PUBLIC
        arcaneum::adapters_storage
        arcaneum::adapters_system
        arcaneum::application
        arcaneum::view_models
        Qt6::Gui
        Qt6::Qml
    PRIVATE
        arcaneum::window
)

# --- Executable ---

qt_add_executable(arcaneum WIN32 main.cpp)

target_compile_definitions(arcaneum PRIVATE ARCANEUM_VERSION="${PROJECT_VERSION}")

target_link_libraries(arcaneum
    PRIVATE
        arcaneum::app
        Qt6::Gui
)

if(WIN32)
    target_link_options(arcaneum PRIVATE /IGNORE:4075)

    # --- Deployment: only the parts of Qt that the application uses ---

    add_custom_command(TARGET arcaneum POST_BUILD
        COMMAND Qt6::windeployqt
            --qmldir "${PROJECT_SOURCE_DIR}/src"
            --qml-deploy-dir "$<TARGET_FILE_DIR:arcaneum>"
            --skip-plugin-types generic,iconengines,imageformats,networkinformation,qmltooling,tls
            --no-compiler-runtime
            --no-opengl-sw
            --no-system-d3d-compiler
            --no-system-dxc-compiler
            --no-translations
            "$<TARGET_FILE:arcaneum>"
        COMMENT "Deploying Qt next to $<TARGET_FILE_NAME:arcaneum>"
        VERBATIM
    )

    install(DIRECTORY "$<TARGET_FILE_DIR:arcaneum>/"
        DESTINATION .
        FILES_MATCHING
            PATTERN "*.dll"
            PATTERN "*.exe"
            PATTERN "qmldir"
    )
endif()
