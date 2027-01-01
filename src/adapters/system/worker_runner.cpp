module arcaneum.adapters.system;

import std;
import arcaneum.application.ports;

namespace arcaneum::adapters {

namespace {

[[noreturn]] void endBecauseOfBug(std::string_view bug) {
    std::println(std::cerr, "Bug: {}", bug);
    std::terminate();
}

template <typename Function>
[[nodiscard]] Function takeFirst(std::deque<Function>& functions) {
    if (functions.empty()) {
        return {};
    }
    auto first = std::move(functions.front());
    functions.pop_front();
    return first;
}

}  // namespace

// The two threads share only this object. Each posted call keeps it alive, also after the end of the runner.
class WorkerRunner::Queue {
public:
    void addTask(Task task) {
        {
            const std::scoped_lock lock{mutex_};
            tasks_.push_back(std::move(task));
            ++unfinished_;
        }
        changed_.notify_all();
    }

    void addDone(DoneCall callDone) {
        {
            const std::scoped_lock lock{mutex_};
            dones_.push_back(std::move(callDone));
            --unfinished_;
        }
        changed_.notify_all();
    }

    [[nodiscard]] Task waitForTask(const std::stop_token& stop) {
        std::unique_lock lock{mutex_};
        changed_.wait(lock, stop, [this] { return !tasks_.empty(); });
        return takeFirst(tasks_);
    }

    [[nodiscard]] DoneCall waitForDone() {
        std::unique_lock lock{mutex_};
        changed_.wait(lock, [this] { return !dones_.empty() || unfinished_ == 0; });
        return takeFirst(dones_);
    }

    [[nodiscard]] DoneCall takeDone() {
        const std::scoped_lock lock{mutex_};
        return takeFirst(dones_);
    }

private:
    std::mutex mutex_;
    std::condition_variable_any changed_;
    std::deque<Task> tasks_;
    std::deque<DoneCall> dones_;
    std::size_t unfinished_ = 0;
};

WorkerRunner::WorkerRunner(Post post)
    : queue_{std::make_shared<Queue>()},
      worker_{[queue = queue_, post = std::move(post)](const std::stop_token& stop) mutable {
          while (auto task = queue->waitForTask(stop)) {
              queue->addDone(doWork(task));
              post([queue] {
                  if (auto callDone = queue->takeDone()) {
                      callDone();
                  }
              });
          }
      }} {}

WorkerRunner::~WorkerRunner() {
    finish();
}

void WorkerRunner::finish() {
    while (auto callDone = queue_->waitForDone()) {
        callDone();
    }
    worker_.request_stop();
}

void WorkerRunner::add(Task task) {
    if (worker_.get_stop_token().stop_requested()) {
        endBecauseOfBug("WorkerRunner got a work after finish");
    }
    queue_->addTask(std::move(task));
}

WorkerRunner::DoneCall WorkerRunner::doWork(Task& task) {
    try {
        return task();
    } catch (const std::exception& exception) {
        endBecauseOfBug(std::format("a work of WorkerRunner threw an exception: {}", exception.what()));
    } catch (...) {
        endBecauseOfBug("a work of WorkerRunner threw an unknown exception");
    }
}

}  // namespace arcaneum::adapters
