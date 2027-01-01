set(QT_NO_PRIVATE_MODULE_WARNING ON)
find_package(Qt6 REQUIRED COMPONENTS GuiPrivate Quick ShaderTools)
qt_standard_project_setup(REQUIRES 6.12)
set(QT_QML_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/qml")

set_property(TARGET Qt6::Platform PROPERTY INTERFACE_COMPILE_OPTIONS "")
