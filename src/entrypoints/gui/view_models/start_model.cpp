#include "start_model.hpp"

#include <QDir>
#include <QStandardPaths>
#include <utility>
#include <variant>

import arcaneum.application.ports;
import arcaneum.domain;

namespace arcaneum::view_models {

namespace {

using application::ArcanumCreateError;
using application::ArcanumLoadError;
using domain::TitleError;

std::filesystem::path toPath(const QString& text) {
    return text.toStdU16String();
}

QString toText(const std::filesystem::path& path) {
    return QString::fromStdU16String(path.generic_u16string());
}

QString messageFor(TitleError error) {
    switch (error) {
        case TitleError::TitleEmpty: return QStringLiteral("Type a name.");
        case TitleError::TitleTooLong: return QStringLiteral("The name is too long. The limit is 200 letters.");
        case TitleError::NotUtf8: return QStringLiteral("This was not possible. Nothing changed.");
    }
    std::unreachable();
}

QString messageFor(ArcanumCreateError error) {
    switch (error) {
        case ArcanumCreateError::AlreadyAnArcanum: return QStringLiteral("There is already an arcanum in this folder.");
        case ArcanumCreateError::NotWritable:
        case ArcanumCreateError::WriteFailed:
            return QStringLiteral("Arcaneum cannot write in this folder. Select another one.");
        case ArcanumCreateError::DiskFull:
            return QStringLiteral("The disk is full. Free some space, or select another folder.");
    }
    std::unreachable();
}

QString messageFor(ArcanumLoadError error, const std::filesystem::path& folder) {
    const auto place = QDir::toNativeSeparators(toText(folder));
    switch (error) {
        case ArcanumLoadError::FolderMissing:
        case ArcanumLoadError::NoArcanum: return QStringLiteral("The arcanum is not in %1.").arg(place);
        case ArcanumLoadError::ArcanumDamaged:
            return QStringLiteral(
                "The file of this arcanum is damaged, so Arcaneum cannot open it. The file was not changed.");
        case ArcanumLoadError::ArcanumNewer:
            return QStringLiteral(
                "A later version of Arcaneum saved this arcanum, so this version cannot open it. "
                "Install the later version. The file was not changed.");
        case ArcanumLoadError::NotReadable: return QStringLiteral("Arcaneum cannot read in %1.").arg(place);
    }
    std::unreachable();
}

}  // namespace

StartModel::StartModel(application::CreateArcanum& createArcanum, application::OpenArcanum& openArcanum,
                       const application::GetArcanum& getArcanum, std::filesystem::path baseFolder, QObject* parent)
    : QObject{parent},
      createArcanum_{createArcanum},
      openArcanum_{openArcanum},
      getArcanum_{getArcanum},
      baseFolder_{std::move(baseFolder)} {}

std::filesystem::path StartModel::defaultBaseFolder() {
    return toPath(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)) / "Arcaneum";
}

QString StartModel::proposeFolder(const QString& name) const {
    return toText(createArcanum_.proposeFolder(baseFolder_, name.toStdString()));
}

void StartModel::createArcanum(const QString& name, const QString& folder) {
    if (busy_ || !arcanumName_.isEmpty()) {
        return;
    }
    setErrorMessage({});
    setBusy(true);

    const auto path = toPath(folder);
    createArcanum_.execute(name.toStdString(), path, [this, path](const application::CreateArcanum::Result& created) {
        if (created) {
            openArcanum(path);
            return;
        }
        setErrorMessage(std::visit([](auto error) { return messageFor(error); }, created.error()));
        setBusy(false);
    });
}

void StartModel::openArcanum(const std::filesystem::path& folder) {
    openArcanum_.execute(folder, [this, folder](application::OpenArcanum::Result opened) {
        if (opened) {
            setArcanumName(QString::fromStdString(getArcanum_.execute().name.text()));
        } else {
            setErrorMessage(messageFor(opened.error(), folder));
        }
        setBusy(false);
    });
}

void StartModel::setArcanumName(const QString& name) {
    if (std::exchange(arcanumName_, name) != name) {
        Q_EMIT arcanumNameChanged();
    }
}

void StartModel::setErrorMessage(const QString& message) {
    if (std::exchange(errorMessage_, message) != message) {
        Q_EMIT errorMessageChanged();
    }
}

void StartModel::setBusy(bool busy) {
    if (std::exchange(busy_, busy) != busy) {
        Q_EMIT busyChanged();
    }
}

}  // namespace arcaneum::view_models
