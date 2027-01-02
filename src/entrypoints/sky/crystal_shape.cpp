module arcaneum.sky;

import std;
import arcaneum.domain;

namespace arcaneum::sky {

namespace {

using domain::ShardKind;

constexpr double kFullTurn = 2.0 * std::numbers::pi;
constexpr double kNodToTheViewer = 0.08;

constexpr double radians(double degrees) {
    return degrees / 360.0 * kFullTurn;
}

constexpr double dot(const Vector3& a, const Vector3& b) {
    return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
}

Vector3 normalized(const Vector3& vector) {
    const auto length = std::hypot(vector.x, vector.y, vector.z);
    return {.x = vector.x / length, .y = vector.y / length, .z = vector.z / length};
}

// The function dice() of docs/ui-prototype.html. The distributions of the standard library can give other numbers
// with each compiler, so only the generator comes from there.
class Dice {
public:
    explicit Dice(double seed)
        : generator_{static_cast<std::minstd_rand0::result_type>(std::lround(seed * 99'991.0) + 17)} {
        generator_.discard(8);
    }

    // From 0 to 1
    [[nodiscard]] double roll() {
        return static_cast<double>(generator_()) / static_cast<double>(std::minstd_rand0::modulus);
    }

    // From minus one half of the width to plus one half of it
    [[nodiscard]] double rollAroundZero(double width) { return (roll() - 0.5) * width; }

private:
    std::minstd_rand0 generator_;
};

// Faces around the vertical axis. All of them touch one circle.
struct Ring {
    double height;      // of the circle
    double radius;      // of the circle
    double slope;       // in degrees: 0 is vertical, and a face with a positive slope looks up
    int faces;          // how many
    double turn;        // as a part of the angle between two faces
    double unevenness;  // 0 gives a regular ring
};

constexpr std::array kShardRings{
    Ring{.height = 0.50, .radius = 0.000, .slope = 24.0, .faces = 6, .turn = 0.10, .unevenness = 0.60},
    Ring{.height = 0.27, .radius = 0.125, .slope = 12.0, .faces = 5, .turn = 0.50, .unevenness = 0.60},
    Ring{.height = 0.00, .radius = 0.150, .slope = 0.0, .faces = 6, .turn = 0.00, .unevenness = 0.50},
    Ring{.height = -0.22, .radius = 0.130, .slope = -11.0, .faces = 5, .turn = 0.30, .unevenness = 0.60},
    Ring{.height = -0.50, .radius = 0.000, .slope = -22.0, .faces = 6, .turn = 0.40, .unevenness = 0.60},
};

constexpr std::array kClueRings{
    Ring{.height = 0.50, .radius = 0.000, .slope = 43.0, .faces = 5, .turn = 0.25, .unevenness = 0.50},
    Ring{.height = 0.24, .radius = 0.270, .slope = 27.0, .faces = 5, .turn = 0.75, .unevenness = 0.60},
    Ring{.height = 0.04, .radius = 0.385, .slope = 2.0, .faces = 7, .turn = 0.10, .unevenness = 0.60},
    Ring{.height = -0.20, .radius = 0.285, .slope = -32.0, .faces = 5, .turn = 0.25, .unevenness = 0.60},
    Ring{.height = -0.50, .radius = 0.000, .slope = -40.0, .faces = 5, .turn = 0.75, .unevenness = 0.50},
};

constexpr std::array kRevelationRings{
    Ring{.height = 0.50, .radius = 0.000, .slope = 31.0, .faces = 6, .turn = 0.00, .unevenness = 0.35},
    Ring{.height = 0.33, .radius = 0.105, .slope = 24.0, .faces = 6, .turn = 0.50, .unevenness = 0.50},
    Ring{.height = 0.13, .radius = 0.180, .slope = 17.0, .faces = 7, .turn = 0.20, .unevenness = 0.50},
    Ring{.height = -0.06, .radius = 0.228, .slope = 7.0, .faces = 7, .turn = 0.60, .unevenness = 0.50},
    Ring{.height = -0.19, .radius = 0.225, .slope = -14.0, .faces = 7, .turn = 0.10, .unevenness = 0.50},
    Ring{.height = -0.33, .radius = 0.150, .slope = -36.0, .faces = 6, .turn = 0.50, .unevenness = 0.50},
    Ring{.height = -0.50, .radius = 0.000, .slope = -47.0, .faces = 6, .turn = 0.00, .unevenness = 0.35},
};

// The function cut() of docs/ui-prototype.html
CrystalShape cutInRings(std::span<const Ring> rings, Dice dice) {
    CrystalShape crystal;
    for (const auto& ring : rings) {
        for (const auto i : std::views::iota(0, ring.faces)) {
            const auto place = i + ring.turn + dice.rollAroundZero(0.62 * ring.unevenness);
            const auto angle = place / ring.faces * kFullTurn;
            const auto slope = radians(ring.slope + dice.rollAroundZero(16.0 * ring.unevenness));
            const auto radius = ring.radius * (1.0 + dice.rollAroundZero(0.20 * ring.unevenness));
            const Vector3 outward{
                .x = std::cos(slope) * std::cos(angle),
                .y = std::sin(slope),
                .z = std::cos(slope) * std::sin(angle),
            };
            const auto distance = (std::cos(slope) * radius) + (std::sin(slope) * ring.height);
            crystal.faces.push_back({.outward = outward, .distance = distance});
        }
    }
    return crystal;
}

struct Wall {
    Vector3 outward;  // has any length
    Vector3 point;    // on the wall
};

// The roof, the straight sides that taper, and the blunt base
constexpr std::array kBlockOutline{
    Wall{.outward = {.x = -0.547, .y = 0.837, .z = 0.10}, .point = {.x = 0.015, .y = 0.500, .z = 0.0}},
    Wall{.outward = {.x = -0.810, .y = 0.587, .z = 0.08}, .point = {.x = -0.215, .y = 0.353, .z = 0.0}},
    Wall{.outward = {.x = -1.000, .y = -0.100, .z = 0.06}, .point = {.x = -0.353, .y = 0.156, .z = 0.0}},
    Wall{.outward = {.x = -0.945, .y = -0.326, .z = 0.05}, .point = {.x = -0.325, .y = -0.160, .z = 0.0}},
    Wall{.outward = {.x = -0.705, .y = -0.710, .z = 0.08}, .point = {.x = -0.120, .y = -0.483, .z = 0.0}},
    Wall{.outward = {.x = 0.620, .y = 0.785, .z = 0.06}, .point = {.x = 0.015, .y = 0.500, .z = 0.0}},
    // NOLINTNEXTLINE(modernize-use-std-numbers): a coordinate, and not the constant of Euler
    Wall{.outward = {.x = 0.816, .y = 0.577, .z = 0.10}, .point = {.x = 0.225, .y = 0.334, .z = 0.0}},
    Wall{.outward = {.x = 0.974, .y = -0.226, .z = 0.05}, .point = {.x = 0.353, .y = 0.153, .z = 0.0}},
    Wall{.outward = {.x = 0.728, .y = -0.685, .z = 0.06}, .point = {.x = 0.090, .y = -0.500, .z = 0.0}},
    Wall{.outward = {.x = 0.060, .y = -1.000, .z = 0.04}, .point = {.x = 0.070, .y = -0.497, .z = 0.0}},
};

// The roof, the large window, its two sides and the foot, first in front and then at the back
constexpr std::array kBlockFrontAndBack{
    Wall{.outward = {.x = 0.05, .y = 0.62, .z = 0.78}, .point = {.x = 0.015, .y = 0.500, .z = 0.0}},
    Wall{.outward = {.x = -0.62, .y = 0.58, .z = 0.53}, .point = {.x = -0.080, .y = 0.330, .z = 0.141}},
    Wall{.outward = {.x = 0.66, .y = 0.56, .z = 0.50}, .point = {.x = 0.080, .y = 0.216, .z = 0.250}},
    Wall{.outward = {.x = 0.00, .y = -0.05, .z = 1.00}, .point = {.x = 0.000, .y = 0.000, .z = 0.250}},
    Wall{.outward = {.x = -0.76, .y = -0.15, .z = 0.63}, .point = {.x = -0.190, .y = 0.115, .z = 0.256}},
    Wall{.outward = {.x = 0.74, .y = -0.22, .z = 0.63}, .point = {.x = 0.250, .y = 0.090, .z = 0.2545}},
    Wall{.outward = {.x = 0.10, .y = -0.80, .z = 0.60}, .point = {.x = 0.000, .y = -0.385, .z = 0.231}},
    Wall{.outward = {.x = -0.05, .y = 0.66, .z = -0.75}, .point = {.x = 0.015, .y = 0.500, .z = 0.0}},
    Wall{.outward = {.x = -0.60, .y = 0.50, .z = -0.62}, .point = {.x = -0.120, .y = 0.280, .z = -0.150}},
    Wall{.outward = {.x = 0.64, .y = 0.52, .z = -0.56}, .point = {.x = 0.120, .y = 0.250, .z = -0.180}},
    Wall{.outward = {.x = 0.04, .y = -0.06, .z = -1.00}, .point = {.x = 0.000, .y = 0.000, .z = -0.240}},
    Wall{.outward = {.x = -0.72, .y = -0.10, .z = -0.68}, .point = {.x = -0.240, .y = 0.000, .z = -0.200}},
    Wall{.outward = {.x = 0.70, .y = -0.16, .z = -0.70}, .point = {.x = 0.240, .y = 0.000, .z = -0.200}},
    Wall{.outward = {.x = -0.08, .y = -0.74, .z = -0.66}, .point = {.x = 0.000, .y = -0.360, .z = -0.220}},
};

Face unevenFace(const Wall& wall, double unevenness, Dice& dice) {
    const auto outward = normalized({
        .x = wall.outward.x + dice.rollAroundZero(unevenness),
        .y = wall.outward.y + dice.rollAroundZero(unevenness),
        .z = wall.outward.z + dice.rollAroundZero(unevenness),
    });
    return {.outward = outward, .distance = dot(outward, wall.point) * (1.0 + dice.rollAroundZero(0.03))};
}

// The function block() of docs/ui-prototype.html
CrystalShape cutAsBlock(Dice dice) {
    const bool mirrored = dice.roll() <= 0.5;

    CrystalShape crystal;
    for (const auto& wall : kBlockOutline) {
        crystal.faces.push_back(unevenFace(wall, 0.05, dice));
    }
    for (const auto& wall : kBlockFrontAndBack) {
        crystal.faces.push_back(unevenFace(wall, 0.09, dice));
    }
    if (mirrored) {
        for (auto& face : crystal.faces) {
            face.outward.x = -face.outward.x;
        }
    }
    return crystal;
}

double turningAngle(double variation, double seconds) {
    const auto speed = 0.05 + (0.05 * variation);
    const bool toTheRight = Dice{variation}.roll() > 0.5;
    return (6.0 * variation) + ((toTheRight ? speed : -speed) * seconds);
}

double swayingAngle(double largest, double variation, double seconds) {
    return largest * std::sin((0.30 * seconds) + (30.0 * variation));
}

double angleAt(ShardKind kind, double variation, double seconds) {
    switch (kind) {
        case ShardKind::Shard:
        case ShardKind::Revelation: return turningAngle(variation, seconds);
        case ShardKind::Clue: return swayingAngle(0.50, variation, seconds);
        case ShardKind::Container: return swayingAngle(0.38, variation, seconds);
    }
    std::unreachable();
}

class Rotation {
public:
    explicit Rotation(double angle) : cos_{std::cos(angle)}, sin_{std::sin(angle)} {}

    // From the first axis to the second one
    [[nodiscard]] std::pair<double, double> operator()(double first, double second) const {
        return {(first * cos_) - (second * sin_), (first * sin_) + (second * cos_)};
    }

private:
    double cos_;
    double sin_;
};

}  // namespace

// Each kind has its own seed, so that two kinds with the same variation do not have the same unevenness.
CrystalShape shape(ShardKind kind, double variation) {
    switch (kind) {
        case ShardKind::Shard: return cutInRings(kShardRings, Dice{variation + 0.1});
        case ShardKind::Clue: return cutInRings(kClueRings, Dice{variation + 0.2});
        case ShardKind::Revelation: return cutInRings(kRevelationRings, Dice{variation + 0.3});
        case ShardKind::Container: return cutAsBlock(Dice{variation + 0.4});
    }
    std::unreachable();
}

CrystalPose poseAt(ShardKind kind, double variation, std::chrono::duration<double> time) {
    const auto seconds = time.count();
    return {
        .angle = angleAt(kind, variation, seconds),
        .lean = Dice{variation}.rollAroundZero(0.06),
        .lift = 0.01 * std::sin((0.55 * seconds) + (40.0 * variation)),
    };
}

// The function turn() of docs/ui-prototype.html
CrystalShape turned(const CrystalShape& shape, const CrystalPose& pose) {
    const Rotation turn{pose.angle};
    const Rotation nod{kNodToTheViewer};
    const Rotation lean{pose.lean};

    auto result = shape;
    for (auto& [outward, distance] : result.faces) {
        std::tie(outward.z, outward.x) = turn(outward.z, outward.x);
        std::tie(outward.y, outward.z) = nod(outward.y, outward.z);
        std::tie(outward.x, outward.y) = lean(outward.x, outward.y);
    }
    return result;
}

}  // namespace arcaneum::sky
