#include <gtest/gtest.h>

import std;
import arcaneum.domain;
import arcaneum.application;

namespace arcaneum::application::test {

namespace {

//--- Compile-time contract

static_assert(!std::is_copy_constructible_v<ArcanumSession>);
static_assert(!std::is_copy_assignable_v<ArcanumSession>);

//--- Helpers

std::filesystem::path folderNamed(std::string_view name) {
    return std::filesystem::current_path().root_path() / "Games" / name;
}

domain::Arcanum arcanumNamed(std::string_view name) {
    return domain::Arcanum{domain::Title::from(name).value()};
}

class ArcanumSessionTest : public ::testing::Test {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-31"); }

    [[nodiscard]] ArcanumSession& session() { return session_; }

private:
    ArcanumSession session_;
};

using ArcanumSessionDeathTest = ArcanumSessionTest;

//--- Open and close

TEST_F(ArcanumSessionTest, IsNotOpenAtFirst) {
    EXPECT_FALSE(session().isOpen());
}

TEST_F(ArcanumSessionTest, GivesTheFolderAndTheArcanumAfterOpen) {
    session().open(folderNamed("Drowned Coast"), arcanumNamed("Drowned Coast"));

    ASSERT_TRUE(session().isOpen());
    EXPECT_EQ(session().folder(), folderNamed("Drowned Coast"));
    EXPECT_EQ(session().arcanum(), arcanumNamed("Drowned Coast"));
}

TEST_F(ArcanumSessionTest, IsNotOpenAfterClose) {
    session().open(folderNamed("Drowned Coast"), arcanumNamed("Drowned Coast"));

    session().close();

    EXPECT_FALSE(session().isOpen());
}

TEST_F(ArcanumSessionTest, OpensAnotherArcanumAfterClose) {
    session().open(folderNamed("Drowned Coast"), arcanumNamed("Drowned Coast"));
    session().close();

    session().open(folderNamed("North Coast"), arcanumNamed("North Coast"));

    ASSERT_TRUE(session().isOpen());
    EXPECT_EQ(session().folder(), folderNamed("North Coast"));
    EXPECT_EQ(session().arcanum(), arcanumNamed("North Coast"));
}

//--- Bugs of the caller

TEST_F(ArcanumSessionDeathTest, OpeningWhileAnArcanumIsOpenEndsTheProgram) {
    session().open(folderNamed("Drowned Coast"), arcanumNamed("Drowned Coast"));

    EXPECT_DEATH(session().open(folderNamed("North Coast"), arcanumNamed("North Coast")),
                 "Bug: .* an arcanum is already open");
}

TEST_F(ArcanumSessionDeathTest, ReadingTheFolderWhileNothingIsOpenEndsTheProgram) {
    EXPECT_DEATH(std::ignore = session().folder(), "Bug: .* no arcanum is open");
}

TEST_F(ArcanumSessionDeathTest, ReadingTheArcanumAfterCloseEndsTheProgram) {
    session().open(folderNamed("Drowned Coast"), arcanumNamed("Drowned Coast"));
    session().close();

    EXPECT_DEATH(std::ignore = session().arcanum(), "Bug: .* no arcanum is open");
}

}  // namespace

}  // namespace arcaneum::application::test
