#include "crystal_faces.hpp"

#include <QMatrix4x4>
#include <QVector3D>
#include <cmath>
#include <cstddef>
#include <numbers>

namespace arcaneum::renderer {

namespace {

constexpr std::size_t kSides = 6;
constexpr float kHalfWidth = 0.14F;
constexpr float kTip = 0.5F;
constexpr float kShoulder = 0.2255F;
constexpr float kHip = -0.0912F;

[[nodiscard]] QVector4D faceThrough(const QVector3D& point, const QVector3D& direction) {
    const auto normal = direction.normalized();
    return {normal, QVector3D::dotProduct(normal, point)};
}

// A point at this distance from the vertical axis. The sides are counted around it, and 0.5 is between two sides.
[[nodiscard]] QVector3D around(float side, float distance, float height) {
    const auto angle = side / static_cast<float>(kSides) * 2.0F * std::numbers::pi_v<float>;
    return {std::cos(angle) * distance, height, std::sin(angle) * distance};
}

[[nodiscard]] float toDegrees(double radians) {
    return static_cast<float>(radians * 180.0 / std::numbers::pi);
}

}  // namespace

// The function cut() of docs/ui-prototype.html, with the values of the shard "Lamp room".
CrystalFaces cutCrystal() {
    const QVector3D top{0.0F, kTip, 0.0F};
    const QVector3D bottom{0.0F, -kTip, 0.0F};
    const auto ringDistance = kHalfWidth / std::cos(std::numbers::pi_v<float> / static_cast<float>(kSides)) * 0.90F;
    const auto ringSlope = std::atan(kHalfWidth / (kTip - kShoulder)) * 0.87F;

    CrystalFaces faces;
    for (std::size_t i = 0; i < kSides; ++i) {
        const auto side = static_cast<float>(i);
        const auto between = side + 0.5F;
        faces.at(i) = faceThrough(around(side, kHalfWidth, kShoulder), around(side, 1.0F, -0.045F));
        faces.at(kSides + i) = faceThrough(top, around(side, kTip - kShoulder, kHalfWidth));
        faces.at((2 * kSides) + i) = faceThrough(around(between, ringDistance, kShoulder - 0.004F),
                                                 around(between, std::cos(ringSlope), std::sin(ringSlope)));
        faces.at((3 * kSides) + i) = faceThrough(bottom, around(between, kTip + kHip, -kHalfWidth));
    }
    return faces;
}

CrystalFaces turned(const CrystalFaces& faces, double angle, double lean) {
    constexpr double kNodToTheViewer = 0.10;

    QMatrix4x4 turn;
    turn.rotate(toDegrees(lean), 0.0F, 0.0F, 1.0F);
    turn.rotate(toDegrees(kNodToTheViewer), 1.0F, 0.0F, 0.0F);
    turn.rotate(toDegrees(angle), 0.0F, 1.0F, 0.0F);

    auto result = faces;
    for (auto& face : result) {
        face = {turn.mapVector(face.toVector3D()), face.w()};
    }
    return result;
}

}  // namespace arcaneum::renderer
