#include "sky_renderer.hpp"

#include <QDebug>
#include <QFile>
#include <QVector3D>
#include <cmath>

#include "sky_item.hpp"

namespace arcaneum::renderer {

namespace {

// The values of the shard "Lamp room" in docs/ui-prototype.html.
constexpr double kSeed = 0.5257;
constexpr double kTurnPerSecond = -0.0763;
constexpr double kLean = -0.0381;

// The same layout as the block "Crystal" in the shaders, by the rules of std140.
struct Uniforms {
    CrystalFaces faces;
    QVector3D paleLight;
    float time = 0.0F;
    QVector3D deepLight;
    float angle = 0.0F;
    float seed = 0.0F;
    float aspectRatio = 1.0F;
    std::array<float, 2> padding{};
};
static_assert(sizeof(Uniforms) == (24 + 3) * sizeof(QVector4D));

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

}  // namespace

// Qt calls this also after each change of the size. The pipeline does not depend on the size.
void SkyRenderer::initialize(QRhiCommandBuffer* /*commands*/) {
    if (rhi_ == rhi()) {
        return;
    }
    rhi_ = rhi();
    qInfo().noquote() << "Graphics device:" << rhi_->driverInfo().deviceName << "with" << rhi_->backendName();

    uniforms_.reset(rhi_->newBuffer(QRhiBuffer::Dynamic, QRhiBuffer::UniformBuffer, sizeof(Uniforms)));
    uniforms_->create();

    bindings_.reset(rhi_->newShaderResourceBindings());
    bindings_->setBindings({
        QRhiShaderResourceBinding::uniformBuffer(
            0, QRhiShaderResourceBinding::VertexStage | QRhiShaderResourceBinding::FragmentStage, uniforms_.get()),
    });
    bindings_->create();

    pipeline_.reset(rhi_->newGraphicsPipeline());
    pipeline_->setShaderStages({
        {QRhiShaderStage::Vertex, loadShader(QStringLiteral("crystal.vert.qsb"))},
        {QRhiShaderStage::Fragment, loadShader(QStringLiteral("crystal.frag.qsb"))},
    });
    pipeline_->setShaderResourceBindings(bindings_.get());
    pipeline_->setRenderPassDescriptor(renderTarget()->renderPassDescriptor());
    pipeline_->create();
}

void SkyRenderer::synchronize(QQuickRhiItem* item) {
    const auto& sky = dynamic_cast<const SkyItem&>(*item);
    colour_ = sky.crystalColour();
    time_ = sky.time();
}

void SkyRenderer::render(QRhiCommandBuffer* commands) {
    const auto size = renderTarget()->pixelSize();
    const auto angle = (kSeed * 6.0) + (time_ * kTurnPerSecond);
    const auto lean = kLean + (std::sin((time_ * 0.3) + (kSeed * 20.0)) * 0.02);
    const Uniforms uniforms{
        .faces = turned(faces_, angle, lean),
        .paleLight = linearLight(withWhite(colour_, 0.74F)),
        .time = static_cast<float>(time_),
        .deepLight = linearLight(colour_),
        .angle = static_cast<float>(angle),
        .seed = static_cast<float>(kSeed),
        .aspectRatio = static_cast<float>(size.width()) / static_cast<float>(size.height()),
    };
    auto* updates = rhi_->nextResourceUpdateBatch();
    updates->updateDynamicBuffer(uniforms_.get(), 0, sizeof(uniforms), &uniforms);

    commands->beginPass(renderTarget(), Qt::black, {1.0F, 0}, updates);
    commands->setGraphicsPipeline(pipeline_.get());
    commands->setViewport({0.0F, 0.0F, static_cast<float>(size.width()), static_cast<float>(size.height())});
    commands->setShaderResources();
    commands->draw(3);
    commands->endPass();
}

}  // namespace arcaneum::renderer
