export module arcaneum.application:open_arcanum;

import std;
import arcaneum.application.ports;
import arcaneum.application.use_cases;
import :arcanum_session;

export namespace arcaneum::application {

class OpenArcanumInteractor final : public OpenArcanum {
public:
    OpenArcanumInteractor(const ArcanumStore& store, BackgroundRunner& runner, ArcanumSession& session) noexcept;

    void execute(const std::filesystem::path& folder, Done done) override;

private:
    const ArcanumStore& store_;
    BackgroundRunner& runner_;
    ArcanumSession& session_;
};

}  // namespace arcaneum::application
