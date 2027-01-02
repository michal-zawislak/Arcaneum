#pragma once

#include <rhi/qrhi.h>

#include <QQuickRhiItemRenderer>
#include <QSizeF>
#include <cstddef>
#include <memory>
#include <vector>

#include "crystal.hpp"

namespace arcaneum::renderer {

class SkyRenderer final : public QQuickRhiItemRenderer {
protected:
    void initialize(QRhiCommandBuffer* commands) override;
    void synchronize(QQuickRhiItem* item) override;
    void render(QRhiCommandBuffer* commands) override;

private:
    void makeRoomFor(std::size_t crystals);

    QRhi* rhi_ = nullptr;
    std::unique_ptr<QRhiBuffer> uniforms_;
    std::unique_ptr<QRhiShaderResourceBindings> bindings_;
    std::unique_ptr<QRhiGraphicsPipeline> pipeline_;

    std::vector<Crystal> crystals_;
    QSizeF size_;
    double time_ = 0.0;
};

}  // namespace arcaneum::renderer
