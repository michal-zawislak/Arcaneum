#pragma once

import std;
import arcaneum.application.ports;
import arcaneum.domain;

namespace arcaneum::application::test {

class MemoryArcanumStore final : public ArcanumStore {
public:
    [[nodiscard]] std::expected<void, ArcanumCreateError> create(const std::filesystem::path& folder,
                                                                 const domain::Arcanum& arcanum) override {
        if (const auto error = std::exchange(nextCreateError_, std::nullopt)) {
            return std::unexpected{*error};
        }
        if (arcana_.contains(folder)) {
            return std::unexpected{ArcanumCreateError::AlreadyAnArcanum};
        }
        addFolder(folder);
        arcana_.emplace(folder, arcanum);
        return {};
    }

    [[nodiscard]] std::expected<domain::Arcanum, ArcanumLoadError> load(
        const std::filesystem::path& folder) const override {
        if (const auto error = std::exchange(nextLoadError_, std::nullopt)) {
            return std::unexpected{*error};
        }
        if (!folders_.contains(folder)) {
            return std::unexpected{ArcanumLoadError::FolderMissing};
        }
        const auto found = arcana_.find(folder);
        if (found == arcana_.end()) {
            return std::unexpected{ArcanumLoadError::NoArcanum};
        }
        return found->second;
    }

    void addFolder(std::filesystem::path folder) {
        while (folders_.insert(folder).second) {
            folder = folder.parent_path();
        }
    }

    void failNextCreate(ArcanumCreateError error) { nextCreateError_ = error; }
    void failNextLoad(ArcanumLoadError error) { nextLoadError_ = error; }

private:
    std::set<std::filesystem::path> folders_;
    std::map<std::filesystem::path, domain::Arcanum> arcana_;
    std::optional<ArcanumCreateError> nextCreateError_;
    mutable std::optional<ArcanumLoadError> nextLoadError_;
};

}  // namespace arcaneum::application::test
