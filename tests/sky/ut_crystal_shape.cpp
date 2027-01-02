#include <gtest/gtest.h>

import std;
import arcaneum.domain;
import arcaneum.sky;

using namespace arcaneum::sky;
using arcaneum::domain::ShardKind;

namespace {

using std::chrono::duration;

//--- Helpers

constexpr int kVariations = 40;
constexpr double kPi = std::numbers::pi;

struct Range {
    double smallest;
    double largest;
};

struct Form {
    std::string_view name;
    ShardKind kind;
    std::size_t faces;
    Range halfWidth;
    bool sameWidthAtEachAngle;
};

struct Sway {
    std::string_view name;
    ShardKind kind;
    double largestAngle;
};

struct Turn {
    std::string_view name;
    ShardKind kind;
};

struct PrototypeFace {
    std::string_view name;
    ShardKind kind;
    double variation;
    Face lastFace;
};

constexpr auto kCaseName = [](const auto& info) { return std::string{info.param.name}; };

auto variations() {
    return std::views::iota(0, kVariations) |
           std::views::transform([](int i) { return static_cast<double>(i) / kVariations; });
}

Vector3 cross(const Vector3& a, const Vector3& b) {
    return {.x = (a.y * b.z) - (a.z * b.y), .y = (a.z * b.x) - (a.x * b.z), .z = (a.x * b.y) - (a.y * b.x)};
}

double dot(const Vector3& a, const Vector3& b) {
    return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
}

// Cramer's rule
std::optional<Vector3> commonPoint(const Face& a, const Face& b, const Face& c) {
    const auto ab = cross(a.outward, b.outward);
    const auto bc = cross(b.outward, c.outward);
    const auto ca = cross(c.outward, a.outward);
    const auto determinant = dot(ab, c.outward);
    if (std::abs(determinant) < 1e-9) {
        return std::nullopt;
    }
    const auto along = [&](double Vector3::* axis) {
        return ((a.distance * bc.*axis) + (b.distance * ca.*axis) + (c.distance * ab.*axis)) / determinant;
    };
    return Vector3{.x = along(&Vector3::x), .y = along(&Vector3::y), .z = along(&Vector3::z)};
}

bool contains(const CrystalShape& crystal, const Vector3& point) {
    return std::ranges::all_of(crystal.faces,
                               [&](const Face& face) { return dot(face.outward, point) <= face.distance + 1e-9; });
}

std::vector<Vector3> cornersOf(const CrystalShape& crystal) {
    const auto& faces = crystal.faces;
    std::vector<Vector3> corners;
    for (std::size_t i = 0; i < faces.size(); ++i) {
        for (std::size_t j = i + 1; j < faces.size(); ++j) {
            for (std::size_t k = j + 1; k < faces.size(); ++k) {
                const auto corner = commonPoint(faces[i], faces[j], faces[k]);
                if (corner && contains(crystal, *corner)) {
                    corners.push_back(*corner);
                }
            }
        }
    }
    return corners;
}

// As a viewer sees it after a turn of the crystal around the vertical axis
double halfWidthOf(const std::vector<Vector3>& corners, double angle) {
    const auto [left, right] =
        std::ranges::minmax(corners | std::views::transform([angle](const Vector3& corner) {
                                return (corner.x * std::cos(angle)) + (corner.z * std::sin(angle));
                            }));
    return (right - left) / 2.0;
}

// The points of a spiral, which have nearly the same distance from each other on a sphere
std::vector<Vector3> directionsToAllSides(int count) {
    const auto goldenAngle = kPi * (3.0 - std::sqrt(5.0));
    return std::views::iota(0, count) | std::views::transform([=](int i) {
               const auto y = 1.0 - (((2.0 * i) + 1.0) / count);
               const auto radius = std::sqrt(1.0 - (y * y));
               const auto angle = goldenAngle * i;
               return Vector3{.x = radius * std::cos(angle), .y = y, .z = radius * std::sin(angle)};
           }) |
           std::ranges::to<std::vector>();
}

double distanceToTheSurface(const CrystalShape& crystal, const Vector3& direction) {
    auto nearest = std::numeric_limits<double>::infinity();
    for (const auto& face : crystal.faces) {
        const auto approach = dot(face.outward, direction);
        if (approach > 0.0) {
            nearest = std::min(nearest, face.distance / approach);
        }
    }
    return nearest;
}

double angleAt(ShardKind kind, double variation, double seconds) {
    return poseAt(kind, variation, duration<double>{seconds}).angle;
}

CrystalShape oneFace(const Vector3& outward) {
    return {.faces = {Face{.outward = outward, .distance = 0.25}}};
}

void expectNear(const Vector3& actual, const Vector3& expected) {
    constexpr double kTolerance = 1e-5;
    EXPECT_NEAR(actual.x, expected.x, kTolerance);
    EXPECT_NEAR(actual.y, expected.y, kTolerance);
    EXPECT_NEAR(actual.z, expected.z, kTolerance);
}

//--- Forms

class CrystalFormTest : public ::testing::TestWithParam<Form> {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-07,FR-16,FR-56"); }
};

TEST_P(CrystalFormTest, HasTheFacesOfItsKind) {
    for (const auto variation : variations()) {
        EXPECT_EQ(shape(GetParam().kind, variation).faces.size(), GetParam().faces) << "variation " << variation;
    }
    EXPECT_LE(GetParam().faces, CrystalShape::kMaxFaces);
}

TEST_P(CrystalFormTest, HasFacesThatLookOutAndHaveADirectionOfLengthOne) {
    for (const auto variation : variations()) {
        for (const auto& face : shape(GetParam().kind, variation).faces) {
            EXPECT_NEAR(dot(face.outward, face.outward), 1.0, 1e-12) << "variation " << variation;
            EXPECT_GT(face.distance, 0.0) << "variation " << variation;
        }
    }
}

TEST_P(CrystalFormTest, IsClosedToAllSides) {
    const auto directions = directionsToAllSides(1'000);
    for (const auto variation : variations()) {
        const auto crystal = shape(GetParam().kind, variation);
        const auto farthest = std::ranges::max(directions | std::views::transform([&](const Vector3& direction) {
                                                   return distanceToTheSurface(crystal, direction);
                                               }));
        EXPECT_LT(farthest, 0.53) << "variation " << variation;
    }
}

TEST_P(CrystalFormTest, HasTheHeightOne) {
    for (const auto variation : variations()) {
        const auto [lowest, highest] =
            std::ranges::minmax(cornersOf(shape(GetParam().kind, variation)) | std::views::transform(&Vector3::y));
        EXPECT_GE(highest, 0.48) << "variation " << variation;
        EXPECT_LE(highest, 0.53) << "variation " << variation;
        EXPECT_GE(-lowest, 0.48) << "variation " << variation;
        EXPECT_LE(-lowest, 0.53) << "variation " << variation;
    }
}

TEST_P(CrystalFormTest, HasTheWidthOfItsKind) {
    const auto angles = GetParam().sameWidthAtEachAngle ? 72 : 1;
    for (const auto variation : variations()) {
        const auto corners = cornersOf(shape(GetParam().kind, variation));
        for (const auto step : std::views::iota(0, angles)) {
            const auto halfWidth = halfWidthOf(corners, 2.0 * kPi * step / angles);
            EXPECT_GE(halfWidth, GetParam().halfWidth.smallest) << "variation " << variation << ", step " << step;
            EXPECT_LE(halfWidth, GetParam().halfWidth.largest) << "variation " << variation << ", step " << step;
        }
    }
}

TEST_P(CrystalFormTest, DependsOnlyOnItsKindAndVariation) {
    std::vector<CrystalShape> others;
    for (const auto variation : variations()) {
        const auto crystal = shape(GetParam().kind, variation);
        EXPECT_EQ(shape(GetParam().kind, variation), crystal) << "variation " << variation;
        EXPECT_FALSE(std::ranges::contains(others, crystal)) << "variation " << variation;
        others.push_back(crystal);
    }
}

INSTANTIATE_TEST_SUITE_P(Kinds, CrystalFormTest,
                         ::testing::Values(Form{"Shard", ShardKind::Shard, 28, {0.14, 0.19}, true},
                                           Form{"Clue", ShardKind::Clue, 27, {0.36, 0.43}, false},
                                           Form{"Revelation", ShardKind::Revelation, 45, {0.22, 0.27}, true},
                                           Form{"Container", ShardKind::Container, 24, {0.33, 0.37}, false}),
                         kCaseName);

//--- The accepted look

class PrototypeTest : public ::testing::TestWithParam<PrototypeFace> {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-07,FR-16,FR-56"); }
};

// The last face depends on all random numbers of the crystal, so it shows also a difference in an earlier face.
TEST_P(PrototypeTest, HasTheSameCrystal) {
    const auto crystal = shape(GetParam().kind, GetParam().variation);

    expectNear(crystal.faces.back().outward, GetParam().lastFace.outward);
    EXPECT_NEAR(crystal.faces.back().distance, GetParam().lastFace.distance, 1e-5);
}

INSTANTIATE_TEST_SUITE_P(
    Kinds, PrototypeTest,
    ::testing::Values(
        PrototypeFace{"Shard", ShardKind::Shard, 0.3, {{0.752354, -0.323322, -0.573956}, 0.161661}},
        PrototypeFace{"Clue", ShardKind::Clue, 0.3, {{0.708073, -0.691611, -0.142501}, 0.345806}},
        PrototypeFace{"Revelation", ShardKind::Revelation, 0.3, {{0.371986, -0.697551, -0.612413}, 0.348775}},
        PrototypeFace{"Container", ShardKind::Container, 0.75, {{-0.057034, -0.767354, -0.638682}, 0.421426}},
        PrototypeFace{"MirroredContainer", ShardKind::Container, 0.3, {{0.091861, -0.778660, -0.620685}, 0.411732}}),
    kCaseName);

//--- Kinds that sway

class CrystalSwayTest : public ::testing::TestWithParam<Sway> {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-16,FR-56"); }
};

TEST_P(CrystalSwayTest, NeverTurnsItsFrontAway) {
    for (const auto variation : variations()) {
        auto largest = 0.0;
        for (const auto second : std::views::iota(0, 600)) {
            largest = std::max(largest, std::abs(angleAt(GetParam().kind, variation, second)));
        }
        EXPECT_LE(largest, GetParam().largestAngle) << "variation " << variation;
        EXPECT_GT(largest, 0.99 * GetParam().largestAngle) << "variation " << variation;
    }
}

INSTANTIATE_TEST_SUITE_P(Kinds, CrystalSwayTest,
                         ::testing::Values(Sway{"Clue", ShardKind::Clue, 0.50},
                                           Sway{"Container", ShardKind::Container, 0.38}),
                         kCaseName);

//--- Kinds that turn

class CrystalTurnTest : public ::testing::TestWithParam<Turn> {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-07"); }

    static double turnedIn(double seconds, double variation) {
        return angleAt(GetParam().kind, variation, seconds) - angleAt(GetParam().kind, variation, 0.0);
    }
};

TEST_P(CrystalTurnTest, MakesAFullTurnIn62To126Seconds) {
    for (const auto variation : variations()) {
        EXPECT_LT(std::abs(turnedIn(62.0, variation)), 2.0 * kPi) << "variation " << variation;
        EXPECT_GT(std::abs(turnedIn(126.0, variation)), 2.0 * kPi) << "variation " << variation;
    }
}

TEST_P(CrystalTurnTest, StartsAtItsOwnAngle) {
    for (const auto variation : variations()) {
        EXPECT_DOUBLE_EQ(angleAt(GetParam().kind, variation, 0.0), 6.0 * variation);
    }
}

TEST_P(CrystalTurnTest, GoesToTheLeftOrToTheRight) {
    const auto toTheRight = [](double variation) { return turnedIn(1.0, variation) > 0.0; };

    EXPECT_TRUE(std::ranges::any_of(variations(), toTheRight));
    EXPECT_FALSE(std::ranges::all_of(variations(), toTheRight));
}

INSTANTIATE_TEST_SUITE_P(Kinds, CrystalTurnTest,
                         ::testing::Values(Turn{"Shard", ShardKind::Shard}, Turn{"Revelation", ShardKind::Revelation}),
                         kCaseName);

//--- Lean and lift

class CrystalPoseTest : public ::testing::Test {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-07,FR-16,FR-56"); }
};

TEST_F(CrystalPoseTest, LeansALittleAndAlwaysInTheSameWay) {
    for (const auto variation : variations()) {
        const auto lean = poseAt(ShardKind::Shard, variation, duration<double>{0.0}).lean;

        EXPECT_LE(std::abs(lean), 0.03) << "variation " << variation;
        EXPECT_EQ(poseAt(ShardKind::Shard, variation, duration<double>{50.0}).lean, lean) << "variation " << variation;
    }
}

TEST_F(CrystalPoseTest, LeansToBothSides) {
    const auto leans = variations() | std::views::transform([](double variation) {
                           return poseAt(ShardKind::Shard, variation, duration<double>{0.0}).lean;
                       }) |
                       std::ranges::to<std::vector>();

    EXPECT_LT(std::ranges::min(leans), -0.02);
    EXPECT_GT(std::ranges::max(leans), 0.02);
}

TEST_F(CrystalPoseTest, RisesAndSinksByOneHundredthOfTheHeight) {
    const auto lifts =
        std::views::iota(0, 600) |
        std::views::transform([](int second) { return poseAt(ShardKind::Clue, 0.3, duration<double>{second}).lift; }) |
        std::ranges::to<std::vector>();

    EXPECT_NEAR(std::ranges::min(lifts), -0.01, 1e-4);
    EXPECT_NEAR(std::ranges::max(lifts), 0.01, 1e-4);
}

//--- Turned faces

class TurnedCrystalTest : public ::testing::Test {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-07,FR-16,FR-56"); }

    static Vector3 turnedDirection(const Vector3& outward, const CrystalPose& pose) {
        return turned(oneFace(outward), pose).faces.front().outward;
    }
};

TEST_F(TurnedCrystalTest, NodsToTheViewer) {
    const auto top = turnedDirection({.x = 0.0, .y = 1.0, .z = 0.0}, {.angle = 0.0, .lean = 0.0, .lift = 0.0});

    expectNear(top, {.x = 0.0, .y = std::cos(0.08), .z = std::sin(0.08)});
}

TEST_F(TurnedCrystalTest, ShowsItsFrontOnTheRightAfterAQuarterTurn) {
    const auto front = turnedDirection({.x = 0.0, .y = 0.0, .z = 1.0}, {.angle = kPi / 2.0, .lean = 0.0, .lift = 0.0});

    expectNear(front, {.x = 1.0, .y = 0.0, .z = 0.0});
}

TEST_F(TurnedCrystalTest, LeansAfterTheTurnAndTheNod) {
    const auto front = turnedDirection({.x = 0.0, .y = 0.0, .z = 1.0}, {.angle = kPi / 2.0, .lean = 0.03, .lift = 0.0});

    expectNear(front, {.x = std::cos(0.03), .y = std::sin(0.03), .z = 0.0});
}

TEST_F(TurnedCrystalTest, KeepsTheDistancesOfItsFaces) {
    const auto crystal = shape(ShardKind::Revelation, 0.3);
    const auto result = turned(crystal, {.angle = 1.0, .lean = 0.02, .lift = 0.01});

    EXPECT_TRUE(std::ranges::equal(result.faces, crystal.faces, {}, &Face::distance, &Face::distance));
}

TEST_F(TurnedCrystalTest, DoesNotMoveWithTheLift) {
    const auto crystal = shape(ShardKind::Container, 0.3);

    EXPECT_EQ(turned(crystal, {.angle = 1.0, .lean = 0.02, .lift = 0.01}),
              turned(crystal, {.angle = 1.0, .lean = 0.02, .lift = 0.0}));
}

}  // namespace
