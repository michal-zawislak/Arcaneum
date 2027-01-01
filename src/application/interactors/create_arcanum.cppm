export module arcaneum.application:create_arcanum;

import std;
import arcaneum.application.ports;
import arcaneum.application.use_cases;

export namespace arcaneum::application {

class CreateArcanumInteractor final : public CreateArcanum {
public:
    CreateArcanumInteractor(ArcanumStore& store, BackgroundRunner& runner) noexcept;

    void execute(std::string_view name, const std::filesystem::path& folder, Done done) override;
    [[nodiscard]] std::filesystem::path proposeFolder(const std::filesystem::path& baseFolder,
                                                      std::string_view name) const override;

private:
    ArcanumStore& store_;
    BackgroundRunner& runner_;
};

}  // namespace arcaneum::application
