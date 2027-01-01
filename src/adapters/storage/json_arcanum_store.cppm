export module arcaneum.adapters.storage:json_arcanum_store;

import std;
import arcaneum.application.ports;
import arcaneum.domain;

export namespace arcaneum::adapters {

class JsonArcanumStore final : public application::ArcanumStore {
public:
    [[nodiscard]] std::expected<void, application::ArcanumCreateError> create(const std::filesystem::path& folder,
                                                                              const domain::Arcanum& arcanum) override;
    [[nodiscard]] std::expected<domain::Arcanum, application::ArcanumLoadError> load(
        const std::filesystem::path& folder) const override;
};

}  // namespace arcaneum::adapters
