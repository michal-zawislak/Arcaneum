#include <gtest/gtest.h>

#include "manual_runner.hpp"
#include "memory_arcanum_store.hpp"

import std;
import arcaneum.application;
import arcaneum.application.ports;
import arcaneum.application.use_cases;
import arcaneum.domain;

namespace arcaneum::application::test {

namespace {

using domain::TitleError;

//--- Helpers

std::filesystem::path gamesFolder() {
    return std::filesystem::current_path().root_path() / "Games";
}

domain::Arcanum arcanumNamed(std::string_view name) {
    return domain::Arcanum{domain::Title::from(name).value()};
}

CreateArcanum::Result failure(CreateArcanum::Error error) {
    return std::unexpected{error};
}

constexpr auto kCaseName = [](const auto& info) { return std::string{info.param.caseName}; };

class CreateArcanumTest : public ::testing::Test {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-31"); }

    void start(std::string_view name, const std::filesystem::path& folder) {
        useCase_.execute(name, folder, [this](CreateArcanum::Result result) { results_.push_back(result); });
    }

    void create(std::string_view name, const std::filesystem::path& folder) {
        start(name, folder);
        runner_.runAll();
    }

    [[nodiscard]] MemoryArcanumStore& store() { return store_; }
    [[nodiscard]] ManualRunner& runner() { return runner_; }
    [[nodiscard]] const CreateArcanum& useCase() const { return useCase_; }
    [[nodiscard]] const std::vector<CreateArcanum::Result>& results() const { return results_; }

private:
    MemoryArcanumStore store_;
    ManualRunner runner_;
    CreateArcanumInteractor useCase_{store_, runner_};
    std::vector<CreateArcanum::Result> results_;
};

using Results = std::vector<CreateArcanum::Result>;

//--- Create

TEST_F(CreateArcanumTest, StoresTheArcanum) {
    const auto folder = gamesFolder() / "Drowned Coast";

    create("Drowned Coast", folder);

    EXPECT_EQ(results(), Results{CreateArcanum::Result{}});
    EXPECT_EQ(store().load(folder), arcanumNamed("Drowned Coast"));
}

TEST_F(CreateArcanumTest, UsesTheGivenFolderAndNotTheName) {
    const auto folder = gamesFolder() / "My first world";

    create("Curse: The Mill?", folder);

    EXPECT_EQ(store().load(folder), arcanumNamed("Curse: The Mill?"));
}

//--- Background work

TEST_F(CreateArcanumTest, DoesNothingBeforeTheRunnerDoesTheWork) {
    start("Drowned Coast", gamesFolder());

    EXPECT_EQ(results(), Results{});
    EXPECT_EQ(store().load(gamesFolder()), std::unexpected{ArcanumLoadError::FolderMissing});
}

TEST_F(CreateArcanumTest, AlsoGivesATitleErrorOnlyAfterTheCall) {
    start("", gamesFolder());

    EXPECT_EQ(results(), Results{});
    runner().runAll();
    EXPECT_EQ(results(), Results{failure(TitleError::TitleEmpty)});
}

TEST_F(CreateArcanumTest, KeepsTheNameAndTheFolderUntilTheWorkRuns) {
    std::string name = "Drowned Coast";
    std::filesystem::path folder = gamesFolder();
    start(name, folder);

    name = "North Coast";
    folder = "changed";
    runner().runAll();

    EXPECT_EQ(store().load(gamesFolder()), arcanumNamed("Drowned Coast"));
}

//--- Names that are not a correct title

struct WrongName {
    std::string_view caseName;
    std::string name;
    TitleError error;
};

class CreateArcanumWrongNameTest : public CreateArcanumTest, public ::testing::WithParamInterface<WrongName> {};

TEST_P(CreateArcanumWrongNameTest, GivesTheErrorAndDoesNotUseTheStore) {
    create(GetParam().name, gamesFolder());

    EXPECT_EQ(results(), Results{failure(GetParam().error)});
    EXPECT_EQ(store().load(gamesFolder()), std::unexpected{ArcanumLoadError::FolderMissing});
}

TEST_P(CreateArcanumWrongNameTest, ProposesTheFolderArcanum) {
    EXPECT_EQ(useCase().proposeFolder(gamesFolder(), GetParam().name), gamesFolder() / "Arcanum");
}

INSTANTIATE_TEST_SUITE_P(Titles, CreateArcanumWrongNameTest,
                         ::testing::Values(WrongName{"Empty", "", TitleError::TitleEmpty},
                                           WrongName{"OnlyWhiteSpace", " \t\n", TitleError::TitleEmpty},
                                           WrongName{"TooLong", std::string(201, 'a'), TitleError::TitleTooLong},
                                           WrongName{"NotUtf8", "\xFF", TitleError::NotUtf8}),
                         kCaseName);

//--- Errors of the store

TEST_F(CreateArcanumTest, RefusesAFolderWithAnArcanumAndDoesNotChangeIt) {
    ASSERT_TRUE(store().create(gamesFolder(), arcanumNamed("North Coast")).has_value());

    create("Drowned Coast", gamesFolder());

    EXPECT_EQ(results(), Results{failure(ArcanumCreateError::AlreadyAnArcanum)});
    EXPECT_EQ(store().load(gamesFolder()), arcanumNamed("North Coast"));
}

struct StoreError {
    std::string_view caseName;
    ArcanumCreateError error;
};

class CreateArcanumStoreErrorTest : public CreateArcanumTest, public ::testing::WithParamInterface<StoreError> {};

TEST_P(CreateArcanumStoreErrorTest, GivesTheErrorAndStoresNothing) {
    store().failNextCreate(GetParam().error);

    create("Drowned Coast", gamesFolder());

    EXPECT_EQ(results(), Results{failure(GetParam().error)});
    EXPECT_EQ(store().load(gamesFolder()), std::unexpected{ArcanumLoadError::FolderMissing});
}

INSTANTIATE_TEST_SUITE_P(AllErrors, CreateArcanumStoreErrorTest,
                         ::testing::Values(StoreError{"AlreadyAnArcanum", ArcanumCreateError::AlreadyAnArcanum},
                                           StoreError{"NotWritable", ArcanumCreateError::NotWritable},
                                           StoreError{"DiskFull", ArcanumCreateError::DiskFull},
                                           StoreError{"WriteFailed", ArcanumCreateError::WriteFailed}),
                         kCaseName);

TEST_F(CreateArcanumTest, CanBeTriedAgainAfterAnError) {
    store().failNextCreate(ArcanumCreateError::DiskFull);
    create("Drowned Coast", gamesFolder());

    create("Drowned Coast", gamesFolder());

    EXPECT_EQ(results(), (Results{failure(ArcanumCreateError::DiskFull), CreateArcanum::Result{}}));
    EXPECT_EQ(store().load(gamesFolder()), arcanumNamed("Drowned Coast"));
}

//--- Proposed folder

TEST_F(CreateArcanumTest, ProposesAFolderWithoutForbiddenCharacters) {
    EXPECT_EQ(useCase().proposeFolder(gamesFolder(), "a:b"), gamesFolder() / "a b");
}

TEST_F(CreateArcanumTest, ProposesAFolderWithPolishLetters) {
    EXPECT_EQ(useCase().proposeFolder(gamesFolder(), "Zażółć gęślą jaźń"), gamesFolder() / u8"Zażółć gęślą jaźń");
}

}  // namespace

}  // namespace arcaneum::application::test
