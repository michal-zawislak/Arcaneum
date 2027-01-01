export module arcaneum.adapters.system:worker_runner;

import std;
import arcaneum.application.ports;

export namespace arcaneum::adapters {

class WorkerRunner final : public application::BackgroundRunner {
public:
    using Call = std::move_only_function<void()>;
    using Post = std::move_only_function<void(Call)>;

    explicit WorkerRunner(Post post);
    WorkerRunner(const WorkerRunner&) = delete;
    WorkerRunner& operator=(const WorkerRunner&) = delete;
    ~WorkerRunner() override;

    void finish() override;

private:
    class Queue;

    void add(Task task) override;
    [[nodiscard]] static DoneCall doWork(Task& task);

    std::shared_ptr<Queue> queue_;
    std::jthread worker_;
};

}  // namespace arcaneum::adapters
