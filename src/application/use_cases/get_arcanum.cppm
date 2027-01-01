export module arcaneum.application.use_cases:get_arcanum;

import std;
import arcaneum.domain;

export namespace arcaneum::application {

class GetArcanum {
public:
    struct Result {
        domain::Title name;
        std::filesystem::path folder;
    };

    GetArcanum() = default;
    GetArcanum(const GetArcanum&) = delete;
    GetArcanum& operator=(const GetArcanum&) = delete;
    virtual ~GetArcanum() = default;

    [[nodiscard]] virtual Result execute() const = 0;
};

}  // namespace arcaneum::application
