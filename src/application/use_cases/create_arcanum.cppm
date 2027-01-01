export module arcaneum.application.use_cases:create_arcanum;

import std;
import arcaneum.application.ports;
import arcaneum.domain;

export namespace arcaneum::application {

class CreateArcanum {
public:
    using Error = std::variant<domain::TitleError, ArcanumCreateError>;
    using Result = std::expected<void, Error>;
    using Done = std::move_only_function<void(Result)>;

    CreateArcanum() = default;
    CreateArcanum(const CreateArcanum&) = delete;
    CreateArcanum& operator=(const CreateArcanum&) = delete;
    virtual ~CreateArcanum() = default;

    virtual void execute(std::string_view name, const std::filesystem::path& folder, Done done) = 0;
    [[nodiscard]] virtual std::filesystem::path proposeFolder(const std::filesystem::path& baseFolder,
                                                              std::string_view name) const = 0;
};

}  // namespace arcaneum::application
