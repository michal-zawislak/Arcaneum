#include <gtest/gtest.h>

import std;
import arcaneum.domain;

using namespace arcaneum::domain;

namespace {

//--- Helpers

struct Combination {
    std::string_view caseName;
    bool clue;
    bool revelation;
    bool isContainer;
    ShardKind kind;
};

constexpr auto kCaseName = [](const auto& info) { return std::string{info.param.caseName}; };

class ShardKindTest : public ::testing::TestWithParam<Combination> {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-02,FR-07,FR-16"); }

    static Marks marks() {
        return Marks{}.with(Mark::Clue, GetParam().clue).with(Mark::Revelation, GetParam().revelation);
    }
};

//--- Combinations

TEST_P(ShardKindTest, ComesFromTheContentsAndTheMarks) {
    EXPECT_EQ(kindOf(marks(), GetParam().isContainer), GetParam().kind);
}

TEST_P(ShardKindTest, DoesNotChangeWithTheMarkFound) {
    EXPECT_EQ(kindOf(marks().with(Mark::Found, true), GetParam().isContainer), GetParam().kind);
}

INSTANTIATE_TEST_SUITE_P(All, ShardKindTest,
                         ::testing::Values(Combination{"NoMark", false, false, false, ShardKind::Shard},
                                           Combination{"Clue", true, false, false, ShardKind::Clue},
                                           Combination{"Revelation", false, true, false, ShardKind::Revelation},
                                           Combination{"ClueAndRevelation", true, true, false, ShardKind::Revelation},
                                           Combination{"Container", false, false, true, ShardKind::Container},
                                           Combination{"ClueContainer", true, false, true, ShardKind::Container},
                                           Combination{"RevelationContainer", false, true, true, ShardKind::Container},
                                           Combination{"AllThree", true, true, true, ShardKind::Container}),
                         kCaseName);

}  // namespace
