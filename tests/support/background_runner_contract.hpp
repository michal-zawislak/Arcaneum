#pragma once

#include <gtest/gtest.h>

import std;
import arcaneum.application.ports;

namespace arcaneum::application::test {

template <typename Setup>
concept BackgroundRunnerSetup = std::default_initializable<Setup> && requires(Setup setup) {
    { setup.runner() } -> std::same_as<BackgroundRunner&>;
};

template <BackgroundRunnerSetup RunnerSetup>
class BackgroundRunnerContract : public ::testing::Test {
protected:
    void SetUp() override { this->RecordProperty("requirements", "FR-23,QR-07"); }

    [[nodiscard]] BackgroundRunner& runner() { return setup_.runner(); }

private:
    RunnerSetup setup_;
};

TYPED_TEST_SUITE_P(BackgroundRunnerContract);

//--- Run

TYPED_TEST_P(BackgroundRunnerContract, RunsTheWorksInTheSequenceOfTheCalls) {
    std::vector<int> works;
    const auto work = [&works](int number) {
        return [&works, number] {
            works.push_back(number);
            return number;
        };
    };

    this->runner().run(work(1), [](int) {});
    this->runner().run(work(2), [](int) {});
    this->runner().finish();

    EXPECT_EQ(works, (std::vector{1, 2}));
}

TYPED_TEST_P(BackgroundRunnerContract, GivesTheResultToDoneButNotInsideRun) {
    std::optional<std::string> result;

    this->runner().run([] { return std::string{"saved"}; }, [&result](std::string text) { result = std::move(text); });

    EXPECT_EQ(result, std::nullopt);
    this->runner().finish();
    EXPECT_EQ(result, "saved");
}

TYPED_TEST_P(BackgroundRunnerContract, GivesEachDoneTheResultOfItsOwnWork) {
    std::vector<std::pair<int, int>> results;

    for (const int number : {1, 2, 3}) {
        this->runner().run([number] { return number * 10; },
                           [&results, number](int result) { results.emplace_back(number, result); });
    }
    this->runner().finish();

    EXPECT_EQ(results, (std::vector<std::pair<int, int>>{{1, 10}, {2, 20}, {3, 30}}));
}

TYPED_TEST_P(BackgroundRunnerContract, CallsDoneOnTheThreadThatCallsRunAndFinish) {
    std::optional<std::thread::id> doneThread;

    this->runner().run([] { return 0; }, [&doneThread](int) { doneThread = std::this_thread::get_id(); });
    this->runner().finish();

    EXPECT_EQ(doneThread, std::this_thread::get_id());
}

TYPED_TEST_P(BackgroundRunnerContract, RunsAWorkThatADoneAdds) {
    std::optional<std::string> result;

    this->runner().run([] { return std::string{"first"}; },
                       [this, &result](std::string first) {
                           this->runner().run([first = std::move(first)] { return first + ", second"; },
                                              [&result](std::string both) { result = std::move(both); });
                       });
    this->runner().finish();

    EXPECT_EQ(result, "first, second");
}

TYPED_TEST_P(BackgroundRunnerContract, MovesAResultThatCannotBeCopied) {
    std::unique_ptr<int> result;

    this->runner().run([number = std::make_unique<int>(7)] mutable { return std::move(number); },
                       [&result](std::unique_ptr<int> number) { result = std::move(number); });
    this->runner().finish();

    ASSERT_NE(result, nullptr);
    EXPECT_EQ(*result, 7);
}

//--- Finish

TYPED_TEST_P(BackgroundRunnerContract, FinishReturnsOnlyAfterTheLastDone) {
    constexpr int kWorks = 100;
    int calls = 0;

    for (int i = 0; i < kWorks; ++i) {
        this->runner().run([] { return 0; }, [&calls](int) { ++calls; });
    }
    this->runner().finish();

    EXPECT_EQ(calls, kWorks);
}

TYPED_TEST_P(BackgroundRunnerContract, FinishWithoutWorksReturns) {
    EXPECT_NO_THROW(this->runner().finish());
}

REGISTER_TYPED_TEST_SUITE_P(BackgroundRunnerContract, RunsTheWorksInTheSequenceOfTheCalls,
                            GivesTheResultToDoneButNotInsideRun, GivesEachDoneTheResultOfItsOwnWork,
                            CallsDoneOnTheThreadThatCallsRunAndFinish, RunsAWorkThatADoneAdds,
                            MovesAResultThatCannotBeCopied, FinishReturnsOnlyAfterTheLastDone,
                            FinishWithoutWorksReturns);

}  // namespace arcaneum::application::test
