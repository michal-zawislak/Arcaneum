#include <gtest/gtest.h>

import std;
import arcaneum.application;
import arcaneum.application.use_cases;
import arcaneum.domain;

namespace arcaneum::application::test {

namespace {

//--- Helpers

std::filesystem::path folderNamed(std::string_view name) {
    return std::filesystem::current_path().root_path() / "Games" / name;
}

domain::Title titleOf(std::string_view name) {
    return domain::Title::from(name).value();
}

class GetArcanumTest : public ::testing::Test {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-31"); }

    void open(std::string_view name) { session_.open(folderNamed(name), domain::Arcanum{titleOf(name)}); }
    void close() { session_.close(); }

    [[nodiscard]] const GetArcanum& useCase() const { return useCase_; }

private:
    ArcanumSession session_;
    GetArcanumInteractor useCase_{session_};
};

using GetArcanumDeathTest = GetArcanumTest;

//--- Result

TEST_F(GetArcanumTest, GivesTheNameAndTheFolderOfTheOpenArcanum) {
    open("Drowned Coast");

    const auto result = useCase().execute();

    EXPECT_EQ(result.name, titleOf("Drowned Coast"));
    EXPECT_EQ(result.folder, folderNamed("Drowned Coast"));
}

TEST_F(GetArcanumTest, GivesANewResultForAnotherArcanumAndKeepsTheFirstOne) {
    open("Drowned Coast");
    const auto first = useCase().execute();
    close();

    open("North Coast");
    const auto second = useCase().execute();

    EXPECT_EQ(second.name, titleOf("North Coast"));
    EXPECT_EQ(second.folder, folderNamed("North Coast"));
    EXPECT_EQ(first.name, titleOf("Drowned Coast"));
    EXPECT_EQ(first.folder, folderNamed("Drowned Coast"));
}

//--- Bugs of the caller

TEST_F(GetArcanumDeathTest, ReadingWhileNothingIsOpenEndsTheProgram) {
    EXPECT_DEATH(std::ignore = useCase().execute(), "Bug: .* no arcanum is open");
}

}  // namespace

}  // namespace arcaneum::application::test
