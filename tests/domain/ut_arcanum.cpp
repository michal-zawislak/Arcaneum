#include <gtest/gtest.h>

import std;
import arcaneum.domain;

using namespace arcaneum::domain;

namespace {

//--- Compile-time contract

static_assert(!std::is_default_constructible_v<Arcanum>);
static_assert(!std::is_constructible_v<Arcanum, std::string>);
static_assert(!std::is_convertible_v<Title, Arcanum>);
static_assert(std::copyable<Arcanum>);
static_assert(std::is_nothrow_move_constructible_v<Arcanum>);
static_assert(std::equality_comparable<Arcanum>);

//--- Helpers

Arcanum arcanumNamed(std::string_view name) {
    return Arcanum{Title::from(name).value()};
}

class ArcanumTest : public ::testing::Test {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-31"); }
};

//--- Name

TEST_F(ArcanumTest, HasTheNameThatItWasMadeWith) {
    const auto name = Title::from("North Coast").value();

    EXPECT_EQ(Arcanum{name}.name(), name);
}

//--- Equality

TEST_F(ArcanumTest, EqualIfTheNamesAreEqual) {
    EXPECT_EQ(arcanumNamed("North Coast"), arcanumNamed("North Coast"));
    EXPECT_NE(arcanumNamed("North Coast"), arcanumNamed("Drowned Coast"));
}

}  // namespace
