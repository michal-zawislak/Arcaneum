#include <QFile>
#include <QGuiApplication>
#include <QString>
#include <QtEnvironmentVariables>

#include "app.hpp"
#include "start_model.hpp"

namespace {

// Otherwise, OpenGL in WSL uses the processor.
void useGraphicsCardInWsl() {
    constexpr auto* kDriver = "GALLIUM_DRIVER";
    if (QFile::exists(QStringLiteral("/dev/dxg")) && !qEnvironmentVariableIsSet(kDriver)) {
        qputenv(kDriver, "d3d12");
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    useGraphicsCardInWsl();

    const QGuiApplication application{argc, argv};
    QGuiApplication::setApplicationVersion(QStringLiteral(ARCANEUM_VERSION));

    arcaneum::App app{arcaneum::view_models::StartModel::defaultBaseFolder()};
    app.show();
    return QGuiApplication::exec();
}
