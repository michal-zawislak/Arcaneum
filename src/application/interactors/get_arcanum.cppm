export module arcaneum.application:get_arcanum;

import std;
import arcaneum.application.use_cases;
import :arcanum_session;

export namespace arcaneum::application {

class GetArcanumInteractor final : public GetArcanum {
public:
    explicit GetArcanumInteractor(const ArcanumSession& session) noexcept : session_{session} {}

    [[nodiscard]] Result execute() const override {
        return {.name = session_.arcanum().name(), .folder = session_.folder()};
    }

private:
    const ArcanumSession& session_;
};

}  // namespace arcaneum::application
