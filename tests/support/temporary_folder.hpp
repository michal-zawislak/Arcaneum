#pragma once

import std;

namespace arcaneum::test {

class TemporaryFolder {
public:
    TemporaryFolder() : path_{std::filesystem::temp_directory_path() / uniqueName()} {
        std::filesystem::create_directories(path_);
    }
    TemporaryFolder(const TemporaryFolder&) = delete;
    TemporaryFolder& operator=(const TemporaryFolder&) = delete;
    // NOLINTNEXTLINE(bugprone-exception-escape)
    ~TemporaryFolder() {
        std::error_code ignored;
        std::filesystem::remove_all(path_, ignored);
    }

    [[nodiscard]] const std::filesystem::path& path() const noexcept { return path_; }

private:
    [[nodiscard]] static std::string uniqueName() {
        std::random_device device;
        return std::format("arcaneum-test-{:08x}{:08x}", device(), device());
    }

    std::filesystem::path path_;
};

inline void writeBytes(const std::filesystem::path& file, std::string_view bytes) {
    std::ofstream{file, std::ios::binary} << bytes;
}

[[nodiscard]] inline std::string bytesOf(const std::filesystem::path& file) {
    std::ifstream stream{file, std::ios::binary};
    return {std::istreambuf_iterator<char>{stream}, std::istreambuf_iterator<char>{}};
}

[[nodiscard]] inline std::set<std::filesystem::path> entriesIn(const std::filesystem::path& folder) {
    return std::filesystem::directory_iterator{folder} |
           std::views::transform([](const auto& entry) { return entry.path().filename(); }) |
           std::ranges::to<std::set>();
}

}  // namespace arcaneum::test
