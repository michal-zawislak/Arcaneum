file(GLOB_RECURSE formatted_files CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/apps/*.cpp"
    "${PROJECT_SOURCE_DIR}/apps/*.hpp"
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/*.cppm"
    "${PROJECT_SOURCE_DIR}/src/*.hpp"
    "${PROJECT_SOURCE_DIR}/tests/*.cpp"
    "${PROJECT_SOURCE_DIR}/tests/*.hpp"
)

add_custom_target(format-check
    COMMAND clang-format --dry-run --Werror ${formatted_files}
    COMMENT "Checking the format of the C++ files"
    VERBATIM
)
