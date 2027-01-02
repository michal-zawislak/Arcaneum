#include "sky_renderer.hpp"

#include <QDebug>
#include <QFile>
#include <QPointF>
#include <QVector2D>
#include <QVector3D>
#include <QVector4D>
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <iterator>
#include <utility>

#include "sky_item.hpp"

import arcaneum.sky;

namespace arcaneum::renderer {

namespace {

constexpr QColor kSky{0x16, 0x18, 0x1b};

// The values of GEMS in docs/ui-prototype.html.
struct Glass {
    float fibres;      // 0: soft, flowing light. 1: fine fibres.
    float deep;        // how fast the light of the star fades on its way through the glass
    float stretch;     // of the fibres, along the height
    float starPower;   // of all light that comes from the star
    float onFaces;     // the part of it that the faces catch
    float aroundStar;  // the part of it that stays near the star
    float window;      // 1: a large clear face, behind which another space can be
};

// The same layout as crystal.glsl, by the rules of std140.
struct Uniforms {
    std::array<QVector4D, sky::CrystalShape::kMaxFaces> faces{};
    std::array<QVector4D, 3> axes{};
    QVector3D paleLight;
    float time = 0.0F;
    QVector3D deepLight;
    float variation = 0.0F;
    QVector2D middle;
    QVector2D size;
    int faceCount = 0;
    float found = 0.0F;
    Glass glass{};
    std::array<float, 3> padding{};
};
static_assert(sizeof(Uniforms) == (48 + 3 + 6) * sizeof(QVector4D));

[[nodiscard]] Glass glassOf(domain::ShardKind kind) {
    using enum domain::ShardKind;
    switch (kind) {
        case Shard:
            return {
                .fibres = 0.0F,
                .deep = 2.2F,
                .stretch = 0.16F,
                .starPower = 1.0F,
                .onFaces = 0.66F,
                .aroundStar = 1.1F,
                .window = 0.0F,
            };
        case Clue:
            return {
                .fibres = 1.0F,
                .deep = 3.0F,
                .stretch = 0.85F,
                .starPower = 1.9F,
                .onFaces = 1.0F,
                .aroundStar = 1.0F,
                .window = 0.0F,
            };
        case Revelation:
            return {
                .fibres = 1.0F,
                .deep = 3.2F,
                .stretch = 0.42F,
                .starPower = 1.6F,
                .onFaces = 0.80F,
                .aroundStar = 1.0F,
                .window = 0.0F,
            };
        case Container:
            return {
                .fibres = 0.0F,
                .deep = 3.1F,
                .stretch = 0.22F,
                .starPower = 1.15F,
                .onFaces = 0.72F,
                .aroundStar = 0.95F,
                .window = 1.0F,
            };
    }
    std::unreachable();
}

[[nodiscard]] QShader loadShader(const QString& name) {
    QFile file{QStringLiteral(":/arcaneum/renderer/shaders/") + name};
    return file.open(QIODevice::ReadOnly) ? QShader::fromSerialized(file.readAll()) : QShader{};
}

[[nodiscard]] QVector3D linearLight(const QColor& colour) {
    const auto linear = [](float value) { return std::pow(value, 2.2F); };
    return {linear(colour.redF()), linear(colour.greenF()), linear(colour.blueF())};
}

[[nodiscard]] QColor withWhite(const QColor& colour, float white) {
    const auto mix = [white](float value) { return value + ((1.0F - value) * white); };
    return QColor::fromRgbF(mix(colour.redF()), mix(colour.greenF()), mix(colour.blueF()));
}

[[nodiscard]] QVector4D toUniform(const sky::Face& face) {
    return {
        static_cast<float>(face.outward.x),
        static_cast<float>(face.outward.y),
        static_cast<float>(face.outward.z),
        static_cast<float>(face.distance),
    };
}

// The axes of a crystal, turned in the same way as its faces.
[[nodiscard]] sky::CrystalShape turnedAxes(const sky::CrystalPose& pose) {
    const sky::CrystalShape axes{
        .faces =
            {
                {.outward = {.x = 1.0, .y = 0.0, .z = 0.0}, .distance = 0.0},
                {.outward = {.x = 0.0, .y = 1.0, .z = 0.0}, .distance = 0.0},
                {.outward = {.x = 0.0, .y = 0.0, .z = 1.0}, .distance = 0.0},
            },
    };
    return sky::turned(axes, pose);
}

[[nodiscard]] Uniforms uniformsOf(const Crystal& crystal, double time, QSizeF picture) {
    const auto pose = sky::poseAt(crystal.kind, crystal.variation, std::chrono::duration<double>{time});
    const auto shape = sky::turned(sky::shape(crystal.kind, crystal.variation), pose);
    const auto axes = turnedAxes(pose);

    // On the screen of the graphics device, x and y go from -1 to 1, and y goes up.
    const QPointF middle{
        (2.0 * crystal.middle.x() / picture.width()) - 1.0,
        1.0 - (2.0 * (crystal.middle.y() - (pose.lift * crystal.height)) / picture.height()),
    };
    const QPointF size{2.0 * crystal.height / picture.width(), 2.0 * crystal.height / picture.height()};

    Uniforms uniforms{
        .paleLight = linearLight(withWhite(crystal.colour, 0.74F)),
        .time = static_cast<float>(time),
        .deepLight = linearLight(crystal.colour),
        .variation = static_cast<float>(crystal.variation),
        .middle = QVector2D{middle},
        .size = QVector2D{size},
        .faceCount = static_cast<int>(shape.faces.size()),
        .found = static_cast<float>(crystal.light),
        .glass = glassOf(crystal.kind),
    };
    std::ranges::transform(shape.faces, uniforms.faces.begin(), toUniform);
    std::ranges::transform(axes.faces, uniforms.axes.begin(), toUniform);
    return uniforms;
}

// The graphics device wants each crystal to start at a round number of bytes.
[[nodiscard]] quint32 spaceForOneCrystal(const QRhi& rhi) {
    return static_cast<quint32>(rhi.ubufAligned(sizeof(Uniforms)));
}

}  // namespace

// Qt calls this also after each change of the size. The pipeline does not depend on the size.
void SkyRenderer::initialize(QRhiCommandBuffer* /*commands*/) {
    if (rhi_ == rhi()) {
        return;
    }
    rhi_ = rhi();
    qInfo().noquote() << "Graphics device:" << rhi_->driverInfo().deviceName << "with" << rhi_->backendName();

    uniforms_.reset(rhi_->newBuffer(QRhiBuffer::Dynamic, QRhiBuffer::UniformBuffer, spaceForOneCrystal(*rhi_)));
    uniforms_->create();

    bindings_.reset(rhi_->newShaderResourceBindings());
    bindings_->setBindings({
        QRhiShaderResourceBinding::uniformBufferWithDynamicOffset(
            0, QRhiShaderResourceBinding::VertexStage | QRhiShaderResourceBinding::FragmentStage, uniforms_.get(),
            sizeof(Uniforms)),
    });
    bindings_->create();

    pipeline_.reset(rhi_->newGraphicsPipeline());
    pipeline_->setShaderStages({
        {QRhiShaderStage::Vertex, loadShader(QStringLiteral("crystal.vert.qsb"))},
        {QRhiShaderStage::Fragment, loadShader(QStringLiteral("crystal.frag.qsb"))},
    });
    pipeline_->setTopology(QRhiGraphicsPipeline::TriangleStrip);
    pipeline_->setShaderResourceBindings(bindings_.get());
    pipeline_->setRenderPassDescriptor(renderTarget()->renderPassDescriptor());
    pipeline_->create();
}

void SkyRenderer::synchronize(QQuickRhiItem* item) {
    const auto& sky = dynamic_cast<const SkyItem&>(*item);
    crystals_ = sky.crystals();
    size_ = sky.size();
    time_ = sky.time();
}

void SkyRenderer::render(QRhiCommandBuffer* commands) {
    makeRoomFor(crystals_.size());

    const auto space = spaceForOneCrystal(*rhi_);
    auto* updates = rhi_->nextResourceUpdateBatch();
    quint32 offset = 0;
    for (const auto& crystal : crystals_) {
        const auto uniforms = uniformsOf(crystal, time_, size_);
        updates->updateDynamicBuffer(uniforms_.get(), offset, sizeof(uniforms), &uniforms);
        offset += space;
    }

    const auto pixels = renderTarget()->pixelSize();
    commands->beginPass(renderTarget(), kSky, {1.0F, 0}, updates);
    commands->setGraphicsPipeline(pipeline_.get());
    commands->setViewport({0.0F, 0.0F, static_cast<float>(pixels.width()), static_cast<float>(pixels.height())});
    for (quint32 start = 0; start < offset; start += space) {
        const QRhiCommandBuffer::DynamicOffset ofCrystal{0, start};
        commands->setShaderResources(bindings_.get(), 1, &ofCrystal);
        commands->draw(4);
    }
    commands->endPass();
}

void SkyRenderer::makeRoomFor(std::size_t crystals) {
    const auto needed = static_cast<quint32>(crystals) * spaceForOneCrystal(*rhi_);
    if (uniforms_->size() < needed) {
        uniforms_->setSize(needed);
        uniforms_->create();
    }
}

}  // namespace arcaneum::renderer
