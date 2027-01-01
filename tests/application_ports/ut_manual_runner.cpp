#include <gtest/gtest.h>

#include "background_runner_contract.hpp"
#include "manual_runner.hpp"

import std;
import arcaneum.application.ports;

namespace arcaneum::application::test {

namespace {

//--- Helpers

class ManualRunnerSetup {
public:
    [[nodiscard]] BackgroundRunner& runner() { return runner_; }

private:
    ManualRunner runner_;
};

class ManualRunnerTest : public ::testing::Test {
protected:
    void add(const std::string& name) {
        runner_.run(
            [this, name] {
                events_.push_back("work " + name);
                return name;
            },
            [this](const std::string& result) { events_.push_back("done " + result); });
    }

    [[nodiscard]] ManualRunner& runner() { return runner_; }
    [[nodiscard]] const std::vector<std::string>& events() const { return events_; }

private:
    ManualRunner runner_;
    std::vector<std::string> events_;
};

using Events = std::vector<std::string>;

//--- Works that wait for the test

TEST_F(ManualRunnerTest, RunsNothingBeforeTheTestAsksForIt) {
    add("A");

    EXPECT_EQ(events(), Events{});
}

TEST_F(ManualRunnerTest, RunNextDoesOneWorkAndCallsItsDone) {
    add("A");
    add("B");

    runner().runNext();

    EXPECT_EQ(events(), (Events{"work A", "done A"}));
}

TEST_F(ManualRunnerTest, RunAllAlsoRunsTheWorksThatADoneAdds) {
    runner().run([] { return 0; }, [this](int) { add("B"); });
    add("A");

    runner().runAll();

    EXPECT_EQ(events(), (Events{"work A", "done A", "work B", "done B"}));
}

//--- Bugs of the caller

TEST_F(ManualRunnerTest, RunNextWithoutAWaitingWorkIsABug) {
    EXPECT_THROW(runner().runNext(), std::logic_error);
}

TEST_F(ManualRunnerTest, RunAfterFinishIsABug) {
    runner().finish();

    EXPECT_THROW(add("A"), std::logic_error);
}

}  // namespace

//--- Contract

INSTANTIATE_TYPED_TEST_SUITE_P(Manual, BackgroundRunnerContract, ::testing::Types<ManualRunnerSetup>);

}  // namespace arcaneum::application::test
