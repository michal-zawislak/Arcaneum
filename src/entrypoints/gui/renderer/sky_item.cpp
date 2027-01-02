#include "sky_item.hpp"

#include <QQuickWindow>
#include <algorithm>
#include <utility>

#include "sky_renderer.hpp"

namespace arcaneum::renderer {

SkyItem::SkyItem(QQuickItem* parent) : QQuickRhiItem{parent} {
    // The base class already has the window here, and it does not call itemChange() of this class for it.
    followWindow();
}

void SkyItem::setCrystals(std::vector<Crystal> crystals) {
    crystals_ = std::move(crystals);
    update();
}

std::vector<Crystal> SkyItem::crystals() const {
    if (crystals_) {
        return *crystals_;
    }
    const Crystal shard{
        .middle = {width() / 2.0, height() / 2.0},
        .height = height() * 860.0 / 1080.0,
        .kind = domain::ShardKind::Shard,
        .variation = 0.5257,
        .colour = {0x2c, 0x62, 0xc8},
        .light = 1.0,
    };
    return {shard};
}

void SkyItem::setTime(double time) {
    if (time == time_) {
        return;
    }
    time_ = time;
    update();
    Q_EMIT timeChanged();
}

void SkyItem::setMotion(bool motion) {
    if (motion == motion_) {
        return;
    }
    motion_ = motion;
    update();
    Q_EMIT motionChanged();
}

void SkyItem::setResolution(double resolution) {
    if (resolution == resolution_) {
        return;
    }
    resolution_ = resolution;
    updatePictureSize();
    Q_EMIT resolutionChanged();
}

QQuickRhiItemRenderer* SkyItem::createRenderer() {
    return new SkyRenderer;  // NOLINT(cppcoreguidelines-owning-memory): Qt Quick deletes it.
}

void SkyItem::itemChange(ItemChange change, const ItemChangeData& value) {
    if (change == ItemSceneChange) {
        followWindow();
    } else if (change == ItemDevicePixelRatioHasChanged) {
        updatePictureSize();
    }
    QQuickRhiItem::itemChange(change, value);
}

void SkyItem::geometryChange(const QRectF& newGeometry, const QRectF& oldGeometry) {
    QQuickRhiItem::geometryChange(newGeometry, oldGeometry);
    updatePictureSize();
}

void SkyItem::followWindow() {
    disconnect(nextPicture_);
    if (window() != nullptr) {
        nextPicture_ = connect(window(), &QQuickWindow::afterAnimating, this, &SkyItem::moveOn);
        updatePictureSize();
    }
}

// The window calls this for each picture that it draws.
void SkyItem::moveOn() {
    if (!motion_ || !isVisible()) {
        return;
    }
    // After a break, for example while the window was hidden, the crystals must not jump.
    constexpr std::chrono::duration<double> kLongestStep{0.05};

    const auto now = std::chrono::steady_clock::now();
    const auto step = std::min<std::chrono::duration<double>>(now - lastPicture_, kLongestStep);
    lastPicture_ = now;
    setTime(time_ + step.count());

    // update() of the item asks for nothing if the item already changed for this picture, for example its crystals.
    window()->update();
}

// Qt makes the picture larger or smaller to the size of the item.
void SkyItem::updatePictureSize() {
    if (window() == nullptr) {
        return;
    }
    const auto pixels = (size() * window()->effectiveDevicePixelRatio() * resolution_).toSize();
    setFixedColorBufferWidth(pixels.width());
    setFixedColorBufferHeight(pixels.height());
}

}  // namespace arcaneum::renderer
