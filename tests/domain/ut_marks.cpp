#include <gtest/gtest.h>

import std;
import arcaneum.domain;

using namespace arcaneum::domain;

namespace {

//--- Compile-time contract

static_assert(std::is_nothrow_default_constructible_v<Marks>);
static_assert(!std::is_constructible_v<Marks, Mark>);
static_assert(std::copyable<Marks>);

//--- Helpers

class MarksTest : public ::testing::Test {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-07,FR-11,FR-16"); }
};

//--- At first

TEST_F(MarksTest, AreAllOffAtFirst) {
    const Marks marks;

    EXPECT_FALSE(marks.has(Mark::Clue));
    EXPECT_FALSE(marks.has(Mark::Revelation));
    EXPECT_FALSE(marks.has(Mark::Found));
}

//--- Combinations

TEST_F(MarksTest, ClueAndRevelationCanBeOnAtTheSameTime) {
    const auto marks = Marks{}.with(Mark::Clue, true).with(Mark::Revelation, true);

    EXPECT_TRUE(marks.has(Mark::Clue));
    EXPECT_TRUE(marks.has(Mark::Revelation));
    EXPECT_FALSE(marks.has(Mark::Found));
}

class MarksCombinationTest : public MarksTest, public ::testing::WithParamInterface<std::tuple<bool, bool, bool>> {};

TEST_P(MarksCombinationTest, IsPermitted) {
    const auto [clue, revelation, found] = GetParam();
    const auto marks = Marks{}.with(Mark::Clue, clue).with(Mark::Revelation, revelation).with(Mark::Found, found);

    EXPECT_EQ(marks.has(Mark::Clue), clue);
    EXPECT_EQ(marks.has(Mark::Revelation), revelation);
    EXPECT_EQ(marks.has(Mark::Found), found);
}

INSTANTIATE_TEST_SUITE_P(All, MarksCombinationTest,
                         ::testing::Combine(::testing::Bool(), ::testing::Bool(), ::testing::Bool()));

//--- Remove a mark

TEST_F(MarksTest, ARemovedMarkLeavesTheOthersOn) {
    const auto all = Marks{}.with(Mark::Clue, true).with(Mark::Revelation, true).with(Mark::Found, true);
    const auto marks = all.with(Mark::Revelation, false);

    EXPECT_TRUE(marks.has(Mark::Clue));
    EXPECT_FALSE(marks.has(Mark::Revelation));
    EXPECT_TRUE(marks.has(Mark::Found));
}

}  // namespace
