#include "app.hpp"

#include <QGuiApplication>
#include <QMetaObject>
#include <QString>
#include <QVariant>
#include <QtLogging>
#include <utility>

namespace arcaneum {

namespace {

void callOnApplicationThread(adapters::WorkerRunner::Call call) {
    QMetaObject::invokeMethod(qApp, std::move(call), Qt::QueuedConnection);
}

}  // namespace

App::App(std::filesystem::path baseFolder)
    : runner_{callOnApplicationThread},
      createArcanum_{store_, runner_},
      openArcanum_{store_, runner_, session_},
      getArcanum_{session_},
      startModel_{createArcanum_, openArcanum_, getArcanum_, std::move(baseFolder)} {
    engine_.setInitialProperties({
        {QStringLiteral("startModel"), QVariant::fromValue(&startModel_)},
        {QStringLiteral("visible"), false},
    });
    engine_.loadFromModule("Arcaneum.Window", "MainWindow");
    window_ = qobject_cast<QWindow*>(engine_.rootObjects().value(0));
    if (window_ == nullptr) {
        qFatal("The window cannot be created.");
    }
}

App::~App() {
    window_->close();
    runner_.finish();
}

}  // namespace arcaneum
