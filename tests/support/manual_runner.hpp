#pragma once

import std;
import arcaneum.application.ports;

namespace arcaneum::application::test {

class ManualRunner final : public BackgroundRunner {
public:
    void runNext() {
        if (waiting_.empty()) {
            throw std::logic_error{"ManualRunner: no work is waiting"};
        }
        auto task = std::move(waiting_.front());
        waiting_.pop_front();
        auto callDone = task();
        callDone();
    }

    void runAll() {
        while (!waiting_.empty()) {
            runNext();
        }
    }

    void finish() override {
        runAll();
        finished_ = true;
    }

private:
    void add(Task task) override {
        if (finished_) {
            throw std::logic_error{"ManualRunner: run after finish"};
        }
        waiting_.push_back(std::move(task));
    }

    std::deque<Task> waiting_;
    bool finished_ = false;
};

}  // namespace arcaneum::application::test
