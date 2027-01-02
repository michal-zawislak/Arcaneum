#pragma once

#include <QObject>
#include <QString>
#include <filesystem>

import arcaneum.application.use_cases;

namespace arcaneum::view_models {

class StartModel : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString arcanumName READ arcanumName NOTIFY arcanumNameChanged FINAL)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged FINAL)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged FINAL)

public:
    StartModel(application::CreateArcanum& createArcanum, application::OpenArcanum& openArcanum,
               const application::GetArcanum& getArcanum, std::filesystem::path baseFolder, QObject* parent = nullptr);

    [[nodiscard]] static std::filesystem::path defaultBaseFolder();

    Q_INVOKABLE [[nodiscard]] QString proposeFolder(const QString& name) const;

    // Also opens the new arcanum. Does nothing while it is busy or an arcanum is open.
    Q_INVOKABLE void createArcanum(const QString& name, const QString& folder);

    // Empty while no arcanum is open.
    [[nodiscard]] QString arcanumName() const { return arcanumName_; }
    // Empty if the last call had no error.
    [[nodiscard]] QString errorMessage() const { return errorMessage_; }
    [[nodiscard]] bool busy() const { return busy_; }

Q_SIGNALS:
    void arcanumNameChanged();
    void errorMessageChanged();
    void busyChanged();

private:
    void openArcanum(const std::filesystem::path& folder);
    void setArcanumName(const QString& name);
    void setErrorMessage(const QString& message);
    void setBusy(bool busy);

    application::CreateArcanum& createArcanum_;
    application::OpenArcanum& openArcanum_;
    const application::GetArcanum& getArcanum_;
    std::filesystem::path baseFolder_;
    QString arcanumName_;
    QString errorMessage_;
    bool busy_ = false;
};

}  // namespace arcaneum::view_models
