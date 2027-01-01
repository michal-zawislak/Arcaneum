#pragma once

#include <QVector4D>
#include <array>

namespace arcaneum::renderer {

// A crystal with the height 1 is the space between flat faces.
// x, y, z: the direction of the face to the outside. w: its distance from the middle.
using CrystalFaces = std::array<QVector4D, 24>;

[[nodiscard]] CrystalFaces cutCrystal();

// The angles are in radians: around the vertical axis, and then to the side.
[[nodiscard]] CrystalFaces turned(const CrystalFaces& faces, double angle, double lean);

}  // namespace arcaneum::renderer
