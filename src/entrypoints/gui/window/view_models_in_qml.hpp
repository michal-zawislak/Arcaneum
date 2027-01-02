#pragma once

#include <QtQmlIntegration/qqmlintegration.h>

#include <QObject>

#include "start_model.hpp"

namespace arcaneum::window {

// The view models do not know QML, so the window gives them their names there.
struct StartModelInQml {
    Q_GADGET
    QML_FOREIGN(arcaneum::view_models::StartModel)
    QML_NAMED_ELEMENT(StartModel)
    QML_UNCREATABLE("The executable creates it")
};

}  // namespace arcaneum::window
