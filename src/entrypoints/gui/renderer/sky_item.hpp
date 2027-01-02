#pragma once

#include <QtQmlIntegration/qqmlintegration.h>

#include <QMetaObject>
#include <QQuickRhiItem>
#include <chrono>
#include <optional>
#include <vector>

#include "crystal.hpp"

namespace arcaneum::renderer {

class SkyItem : public QQuickRhiItem {
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(double time READ time WRITE setTime NOTIFY timeChanged FINAL)
    Q_PROPERTY(bool motion READ motion WRITE setMotion NOTIFY motionChanged FINAL)
    Q_PROPERTY(double resolution READ resolution WRITE setResolution NOTIFY resolutionChanged FINAL)

public:
    explicit SkyItem(QQuickItem* parent = nullptr);

    // A later crystal is in front of an earlier one. Before the first call, one found shard is in the middle.
    void setCrystals(std::vector<Crystal> crystals);
    [[nodiscard]] std::vector<Crystal> crystals() const;

    // In seconds. It goes on by itself while the motion is on and the item is visible.
    [[nodiscard]] double time() const { return time_; }
    void setTime(double time);

    [[nodiscard]] bool motion() const { return motion_; }
    void setMotion(bool motion);

    // How many pixels are calculated for each pixel of the window, in each direction.
    [[nodiscard]] double resolution() const { return resolution_; }
    void setResolution(double resolution);

Q_SIGNALS:
    void timeChanged();
    void motionChanged();
    void resolutionChanged();

protected:
    QQuickRhiItemRenderer* createRenderer() override;
    void itemChange(ItemChange change, const ItemChangeData& value) override;
    void geometryChange(const QRectF& newGeometry, const QRectF& oldGeometry) override;

private:
    void followWindow();
    void moveOn();
    void updatePictureSize();

    std::optional<std::vector<Crystal>> crystals_;
    double time_ = 0.0;
    bool motion_ = true;
    double resolution_ = 2.0;
    std::chrono::steady_clock::time_point lastPicture_;
    QMetaObject::Connection nextPicture_;
};

}  // namespace arcaneum::renderer
