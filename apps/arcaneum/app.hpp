#pragma once

#include <QQmlApplicationEngine>
#include <QWindow>
#include <filesystem>

#include "start_model.hpp"

import arcaneum.adapters.storage;
import arcaneum.adapters.system;
import arcaneum.application;

namespace arcaneum {

// Needs a QGuiApplication that lives longer.
class App {
public:
    explicit App(std::filesystem::path baseFolder);
    App(const App&) = delete;
    App& operator=(const App&) = delete;
    ~App();

    void show() { window_->show(); }

private:
    adapters::JsonArcanumStore store_;
    adapters::WorkerRunner runner_;
    application::ArcanumSession session_;
    application::CreateArcanumInteractor createArcanum_;
    application::OpenArcanumInteractor openArcanum_;
    application::GetArcanumInteractor getArcanum_;
    view_models::StartModel startModel_;
    QQmlApplicationEngine engine_;
    QWindow* window_ = nullptr;
};

}  // namespace arcaneum
