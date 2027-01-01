include(Qt)

qt_add_executable(arcaneum WIN32 main.cpp)

target_compile_definitions(arcaneum PRIVATE ARCANEUM_VERSION="${PROJECT_VERSION}")

target_link_libraries(arcaneum
    PRIVATE
        arcaneum::renderer
        Qt6::Quick
        mz::compile_options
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
