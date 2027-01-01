#include <QGuiApplication>
#include <QQuickView>

int main(int argc, char* argv[]) {
    const QGuiApplication app{argc, argv};
    QGuiApplication::setApplicationVersion(QStringLiteral(ARCANEUM_VERSION));

    QQuickView window;
    window.setTitle(QStringLiteral("Arcaneum"));
    window.setResizeMode(QQuickView::SizeRootObjectToView);
    window.loadFromModule("Arcaneum.Renderer", "SkyItem");
    window.resize(1280, 800);
    window.show();

    return QGuiApplication::exec();
}
