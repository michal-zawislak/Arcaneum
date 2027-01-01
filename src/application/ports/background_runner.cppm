export module arcaneum.application.ports:background_runner;

import std;

export namespace arcaneum::application {

class BackgroundRunner {
public:
    BackgroundRunner() = default;
    BackgroundRunner(const BackgroundRunner&) = delete;
    BackgroundRunner& operator=(const BackgroundRunner&) = delete;
    virtual ~BackgroundRunner() = default;

    template <std::invocable Work, std::invocable<std::invoke_result_t<Work>> Done>
    void run(Work work, Done done) {
        add([work = std::move(work), done = std::move(done)] mutable -> DoneCall {
            return [result = std::invoke(std::move(work)), done = std::move(done)] mutable {
                std::invoke(std::move(done), std::move(result));
            };
        });
    }

    virtual void finish() = 0;

protected:
    using DoneCall = std::move_only_function<void()>;
    using Task = std::move_only_function<DoneCall()>;

private:
    virtual void add(Task task) = 0;
};

}  // namespace arcaneum::application
