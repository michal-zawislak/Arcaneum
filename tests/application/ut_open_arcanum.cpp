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

//--- Helpers

std::filesystem::path folderNamed(std::string_view name) {
    return std::filesystem::current_path().root_path() / "Games" / name;
}

domain::Arcanum arcanumNamed(std::string_view name) {
    return domain::Arcanum{domain::Title::from(name).value()};
}

OpenArcanum::Result failure(OpenArcanum::Error error) {
    return std::unexpected{error};
}

constexpr auto kCaseName = [](const auto& info) { return std::string{info.param.caseName}; };

class OpenArcanumTest : public ::testing::Test {
protected:
    void SetUp() override {
        RecordProperty("requirements", "FR-26,FR-31,FR-33");
        ASSERT_TRUE(store_.create(folderNamed("Drowned Coast"), arcanumNamed("Drowned Coast")).has_value());
    }

    void start(const std::filesystem::path& folder) {
        useCase_.execute(folder, [this](OpenArcanum::Result result) { results_.push_back(result); });
    }

    void open(const std::filesystem::path& folder) {
        start(folder);
        runner_.runAll();
    }

    [[nodiscard]] MemoryArcanumStore& store() { return store_; }
    [[nodiscard]] ManualRunner& runner() { return runner_; }
    [[nodiscard]] const ArcanumSession& session() const { return session_; }
    [[nodiscard]] OpenArcanum& useCase() { return useCase_; }
    [[nodiscard]] const std::vector<OpenArcanum::Result>& results() const { return results_; }

private:
    MemoryArcanumStore store_;
    ManualRunner runner_;
    ArcanumSession session_;
    OpenArcanumInteractor useCase_{store_, runner_, session_};
    std::vector<OpenArcanum::Result> results_;
};

using Results = std::vector<OpenArcanum::Result>;

//--- Open

TEST_F(OpenArcanumTest, OpensTheFolderAndItsArcanumInTheSession) {
    open(folderNamed("Drowned Coast"));

    EXPECT_EQ(results(), Results{OpenArcanum::Result{}});
    ASSERT_TRUE(session().isOpen());
    EXPECT_EQ(session().folder(), folderNamed("Drowned Coast"));
    EXPECT_EQ(session().arcanum(), arcanumNamed("Drowned Coast"));
}

TEST_F(OpenArcanumTest, OpensAnArcanumInAFolderWithAnotherName) {
    ASSERT_TRUE(store().create(folderNamed("From my old computer"), arcanumNamed("North Coast")).has_value());

    open(folderNamed("From my old computer"));

    ASSERT_TRUE(session().isOpen());
    EXPECT_EQ(session().folder(), folderNamed("From my old computer"));
    EXPECT_EQ(session().arcanum(), arcanumNamed("North Coast"));
}

TEST_F(OpenArcanumTest, HasOpenedTheArcanumWhenDoneIsCalled) {
    std::optional<domain::Arcanum> openInDone;

    useCase().execute(folderNamed("Drowned Coast"), [&](OpenArcanum::Result) {
        if (session().isOpen()) {
            openInDone = session().arcanum();
        }
    });
    runner().runAll();

    EXPECT_EQ(openInDone, arcanumNamed("Drowned Coast"));
}

//--- Background work

TEST_F(OpenArcanumTest, DoesNothingBeforeTheRunnerDoesTheWork) {
    start(folderNamed("Drowned Coast"));

    EXPECT_EQ(results(), Results{});
    EXPECT_FALSE(session().isOpen());
}

TEST_F(OpenArcanumTest, AlsoGivesAnErrorOnlyAfterTheCall) {
    start(folderNamed("North Coast"));

    EXPECT_EQ(results(), Results{});
    runner().runAll();
    EXPECT_EQ(results(), Results{failure(ArcanumLoadError::FolderMissing)});
}

TEST_F(OpenArcanumTest, KeepsTheFolderUntilTheWorkRuns) {
    auto folder = folderNamed("Drowned Coast");
    start(folder);

    folder = "changed";
    runner().runAll();

    ASSERT_TRUE(session().isOpen());
    EXPECT_EQ(session().folder(), folderNamed("Drowned Coast"));
}

//--- Errors of the store

struct StoreError {
    std::string_view caseName;
    ArcanumLoadError error;
};

class OpenArcanumStoreErrorTest : public OpenArcanumTest, public ::testing::WithParamInterface<StoreError> {};

TEST_P(OpenArcanumStoreErrorTest, GivesTheErrorAndTheSessionStaysClosed) {
    store().failNextLoad(GetParam().error);

    open(folderNamed("Drowned Coast"));

    EXPECT_EQ(results(), Results{failure(GetParam().error)});
    EXPECT_FALSE(session().isOpen());
}

INSTANTIATE_TEST_SUITE_P(AllErrors, OpenArcanumStoreErrorTest,
                         ::testing::Values(StoreError{"FolderMissing", ArcanumLoadError::FolderMissing},
                                           StoreError{"NoArcanum", ArcanumLoadError::NoArcanum},
                                           StoreError{"ArcanumDamaged", ArcanumLoadError::ArcanumDamaged},
                                           StoreError{"ArcanumNewer", ArcanumLoadError::ArcanumNewer},
                                           StoreError{"NotReadable", ArcanumLoadError::NotReadable}),
                         kCaseName);

TEST_F(OpenArcanumTest, CanBeTriedAgainAfterAnError) {
    store().failNextLoad(ArcanumLoadError::NotReadable);
    open(folderNamed("Drowned Coast"));

    open(folderNamed("Drowned Coast"));

    EXPECT_EQ(results(), (Results{failure(ArcanumLoadError::NotReadable), OpenArcanum::Result{}}));
    EXPECT_TRUE(session().isOpen());
}

}  // namespace

}  // namespace arcaneum::application::test
