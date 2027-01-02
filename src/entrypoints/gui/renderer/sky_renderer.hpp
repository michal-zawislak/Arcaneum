#pragma once

#include <rhi/qrhi.h>

#include <QColor>
#include <QQuickRhiItemRenderer>
#include <memory>

#include "crystal_faces.hpp"

namespace arcaneum::renderer {

class SkyRenderer final : public QQuickRhiItemRenderer {
protected:
    void initialize(QRhiCommandBuffer* commands) override;
    void synchronize(QQuickRhiItem* item) override;
    void render(QRhiCommandBuffer* commands) override;

private:
    QRhi* rhi_ = nullptr;
    std::unique_ptr<QRhiBuffer> uniforms_;
    std::unique_ptr<QRhiShaderResourceBindings> bindings_;
    std::unique_ptr<QRhiGraphicsPipeline> pipeline_;

    CrystalFaces faces_ = cutCrystal();
    QColor colour_;
    double time_ = 0.0;
};

}  // namespace arcaneum::renderer
