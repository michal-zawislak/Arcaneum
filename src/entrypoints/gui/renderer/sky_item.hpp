#pragma once

#include <QtQmlIntegration/qqmlintegration.h>

#include <QColor>
#include <QMetaObject>
#include <QQuickRhiItem>
#include <chrono>

namespace arcaneum::renderer {

class SkyItem : public QQuickRhiItem {
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QColor crystalColour READ crystalColour WRITE setCrystalColour NOTIFY crystalColourChanged FINAL)
    Q_PROPERTY(double time READ time WRITE setTime NOTIFY timeChanged FINAL)
    Q_PROPERTY(bool motion READ motion WRITE setMotion NOTIFY motionChanged FINAL)

public:
    explicit SkyItem(QQuickItem* parent = nullptr);

    [[nodiscard]] QColor crystalColour() const { return crystalColour_; }
    void setCrystalColour(const QColor& colour);

    // In seconds. It goes on by itself while the motion is on and the item is visible.
    [[nodiscard]] double time() const { return time_; }
    void setTime(double time);

    [[nodiscard]] bool motion() const { return motion_; }
    void setMotion(bool motion);

Q_SIGNALS:
    void crystalColourChanged();
    void timeChanged();
    void motionChanged();

protected:
    QQuickRhiItemRenderer* createRenderer() override;
    void itemChange(ItemChange change, const ItemChangeData& value) override;

private:
    void followWindow();
    void moveOn();

    QColor crystalColour_{0x2c, 0x62, 0xc8};
    double time_ = 0.0;
    bool motion_ = true;
    std::chrono::steady_clock::time_point lastPicture_;
    QMetaObject::Connection nextPicture_;
};

}  // namespace arcaneum::renderer
