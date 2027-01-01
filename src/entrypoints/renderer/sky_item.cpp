#include "sky_item.hpp"

#include <QQuickWindow>
#include <algorithm>

#include "sky_renderer.hpp"

namespace arcaneum::renderer {

SkyItem::SkyItem(QQuickItem* parent) : QQuickRhiItem{parent} {
    // The base class already has the window here, and it does not call itemChange() of this class for it.
    followWindow();
}

void SkyItem::setCrystalColour(const QColor& colour) {
    if (colour == crystalColour_) {
        return;
    }
    crystalColour_ = colour;
    update();
    Q_EMIT crystalColourChanged();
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

QQuickRhiItemRenderer* SkyItem::createRenderer() {
    return new SkyRenderer;  // NOLINT(cppcoreguidelines-owning-memory): Qt Quick deletes it.
}

void SkyItem::itemChange(ItemChange change, const ItemChangeData& value) {
    if (change == ItemSceneChange) {
        followWindow();
    }
    QQuickRhiItem::itemChange(change, value);
}

void SkyItem::followWindow() {
    disconnect(nextPicture_);
    if (window() != nullptr) {
        nextPicture_ = connect(window(), &QQuickWindow::afterAnimating, this, &SkyItem::moveOn);
    }
}

// The window calls this for each picture that it draws.
void SkyItem::moveOn() {
    if (!motion_ || !isVisible()) {
        return;
    }
    // After a break, for example while the window was hidden, the crystal must not jump.
    constexpr std::chrono::duration<double> kLongestStep{0.05};

    const auto now = std::chrono::steady_clock::now();
    const auto step = std::min<std::chrono::duration<double>>(now - lastPicture_, kLongestStep);
    lastPicture_ = now;
    setTime(time_ + step.count());

    // update() of the item asks for nothing if the item already changed for this picture, for example its colour.
    window()->update();
}

}  // namespace arcaneum::renderer
