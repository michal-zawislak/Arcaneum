#include <gtest/gtest.h>

#include "background_runner_contract.hpp"

import std;
import arcaneum.adapters.system;
import arcaneum.application.ports;

namespace arcaneum::adapters::test {

namespace {

//--- Helpers

class PostedCalls {
public:
    [[nodiscard]] WorkerRunner::Post post() {
        return [this](WorkerRunner::Call call) { add(std::move(call)); };
    }

    void waitForNextAndRunIt() {
        std::unique_lock lock{mutex_};
        added_.wait(lock, [this] { return !calls_.empty(); });
        auto call = std::move(calls_.front());
        calls_.pop_front();
        lock.unlock();

        call();
    }

private:
    void add(WorkerRunner::Call call) {
        {
            const std::scoped_lock lock{mutex_};
            calls_.push_back(std::move(call));
        }
        added_.notify_one();
    }

    std::mutex mutex_;
    std::condition_variable added_;
    std::deque<WorkerRunner::Call> calls_;
};

class WorkerRunnerSetup {
public:
    [[nodiscard]] application::BackgroundRunner& runner() { return runner_; }

private:
    PostedCalls calls_;
    WorkerRunner runner_{calls_.post()};
};

class WorkerRunnerTest : public ::testing::Test {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-23,QR-07"); }

    [[nodiscard]] PostedCalls& calls() { return calls_; }

private:
    PostedCalls calls_;
};

using WorkerRunnerDeathTest = WorkerRunnerTest;

int throwError() {
    throw std::runtime_error{"no such sigil"};
}

int throwNumber() {
    // A library can throw any type.
    throw 7;  // NOLINT(bugprone-std-exception-baseclass)
}

void runAndFinish(WorkerRunner::Post post, std::invocable auto work) {
    WorkerRunner runner{std::move(post)};
    runner.run(std::move(work), [](int) {});
    runner.finish();
}

void runAfterFinish(WorkerRunner::Post post) {
    WorkerRunner runner{std::move(post)};
    runner.finish();
    runner.run([] { return 0; }, [](int) {});
}

//--- Threads

TEST_F(WorkerRunnerTest, DoesAllWorksOnOneOtherThread) {
    std::vector<std::thread::id> threads;
    const auto note = [&threads](std::thread::id thread) { threads.push_back(thread); };
    WorkerRunner runner{calls().post()};

    runner.run([] { return std::this_thread::get_id(); }, note);
    runner.run([] { return std::this_thread::get_id(); }, note);
    runner.finish();

    ASSERT_EQ(threads.size(), 2);
    EXPECT_NE(threads[0], std::this_thread::get_id());
    EXPECT_EQ(threads[0], threads[1]);
}

TEST_F(WorkerRunnerTest, ThePostedCallCallsDoneWithoutFinish) {
    std::optional<std::string> result;
    std::optional<std::thread::id> doneThread;
    WorkerRunner runner{calls().post()};

    runner.run([] { return std::string{"saved"}; },
               [&](std::string text) {
                   result = std::move(text);
                   doneThread = std::this_thread::get_id();
               });
    calls().waitForNextAndRunIt();

    EXPECT_EQ(result, "saved");
    EXPECT_EQ(doneThread, std::this_thread::get_id());
}

TEST_F(WorkerRunnerTest, HasNoDataRaceWith1000Works) {
    constexpr int kWorks = 1000;
    int works = 0;
    std::vector<int> results;
    WorkerRunner runner{calls().post()};

    for (int i = 0; i < kWorks; ++i) {
        runner.run([&works] { return ++works; }, [&results](int result) { results.push_back(result); });
    }
    for (int i = 0; i < kWorks / 2; ++i) {
        calls().waitForNextAndRunIt();
    }
    runner.finish();

    EXPECT_EQ(works, kWorks);
    EXPECT_TRUE(std::ranges::equal(results, std::views::iota(1, kWorks + 1)));
}

//--- End

TEST_F(WorkerRunnerTest, TheDestructorWaitsForTheRunningWorkAndForTheQueue) {
    std::latch secondIsRunning{1};
    std::latch secondMayEnd{1};
    std::vector<std::string> results;
    const auto note = [&results](const std::string& result) { results.push_back(result); };

    {
        WorkerRunner runner{calls().post()};
        // Only the destructor calls this done, so the second work is still running at that time.
        runner.run([] { return std::string{"first"}; },
                   [&](const std::string& result) {
                       secondIsRunning.wait();
                       note(result);
                       secondMayEnd.count_down();
                   });
        runner.run(
            [&] {
                secondIsRunning.count_down();
                secondMayEnd.wait();
                return std::string{"second"};
            },
            note);
        runner.run([] { return std::string{"third"}; }, note);
    }

    EXPECT_EQ(results, (std::vector<std::string>{"first", "second", "third"}));
}

TEST_F(WorkerRunnerTest, APostedCallDoesNothingAfterTheEndOfTheRunner) {
    int dones = 0;
    {
        WorkerRunner runner{calls().post()};
        runner.run([] { return 0; }, [&dones](int) { ++dones; });
    }
    ASSERT_EQ(dones, 1);

    calls().waitForNextAndRunIt();

    EXPECT_EQ(dones, 1);
}

//--- Bugs

TEST_F(WorkerRunnerDeathTest, AnExceptionInAWorkEndsTheProgram) {
    EXPECT_DEATH(runAndFinish(calls().post(), throwError), "Bug: .*exception.*no such sigil");
}

TEST_F(WorkerRunnerDeathTest, AnExceptionWithoutATextEndsTheProgram) {
    EXPECT_DEATH(runAndFinish(calls().post(), throwNumber), "Bug: .*unknown exception");
}

TEST_F(WorkerRunnerDeathTest, RunAfterFinishEndsTheProgram) {
    EXPECT_DEATH(runAfterFinish(calls().post()), "Bug: .*after finish");
}

}  // namespace

}  // namespace arcaneum::adapters::test

namespace arcaneum::application::test {

INSTANTIATE_TYPED_TEST_SUITE_P(Worker, BackgroundRunnerContract, ::testing::Types<adapters::test::WorkerRunnerSetup>);

}  // namespace arcaneum::application::test
