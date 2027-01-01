export module arcaneum.application.use_cases:open_arcanum;

import std;
import arcaneum.application.ports;

export namespace arcaneum::application {

class OpenArcanum {
public:
    using Error = ArcanumLoadError;
    using Result = std::expected<void, Error>;
    using Done = std::move_only_function<void(Result)>;

    OpenArcanum() = default;
    OpenArcanum(const OpenArcanum&) = delete;
    OpenArcanum& operator=(const OpenArcanum&) = delete;
    virtual ~OpenArcanum() = default;

    virtual void execute(const std::filesystem::path& folder, Done done) = 0;
};

}  // namespace arcaneum::application
