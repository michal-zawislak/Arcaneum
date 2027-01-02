export module arcaneum.sky:crystal_shape;

import std;
import arcaneum.domain;

export namespace arcaneum::sky {

// x goes to the right, y up, and z to the viewer.
struct Vector3 {
    double x;
    double y;
    double z;

    friend bool operator==(const Vector3&, const Vector3&) = default;
};

struct Face {
    Vector3 outward;  // has the length 1
    double distance;  // from the middle of the crystal

    friend bool operator==(const Face&, const Face&) = default;
};

// The space between flat faces. It has the height 1, and its middle is the point (0, 0, 0).
struct CrystalShape {
    static constexpr std::size_t kMaxFaces = 48;

    std::vector<Face> faces;

    friend bool operator==(const CrystalShape&, const CrystalShape&) = default;
};

// The angles are in radians, and the lift is a part of the height.
struct CrystalPose {
    double angle;  // around the vertical axis
    double lean;   // to the side
    double lift;
};

// The variation is a number from 0 up to 1, without 1. It makes the small differences between two crystals of one kind.
[[nodiscard]] CrystalShape shape(domain::ShardKind kind, double variation);

[[nodiscard]] CrystalPose poseAt(domain::ShardKind kind, double variation, std::chrono::duration<double> time);

// Without the lift, which moves the crystal and not its faces.
[[nodiscard]] CrystalShape turned(const CrystalShape& shape, const CrystalPose& pose);

}  // namespace arcaneum::sky
