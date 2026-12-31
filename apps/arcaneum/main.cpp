#include <QGuiApplication>
#include <QQuickWindow>

int main(int argc, char* argv[]) {
    const QGuiApplication app{argc, argv};
    QGuiApplication::setApplicationVersion(QStringLiteral(ARCANEUM_VERSION));

    QQuickWindow window;
    window.setTitle(QStringLiteral("Arcaneum"));
    window.resize(1280, 800);
    window.show();

    return QGuiApplication::exec();
}
