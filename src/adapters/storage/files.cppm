export module arcaneum.adapters.storage.files;

import std;

export namespace arcaneum::adapters {

[[nodiscard]] std::expected<std::string, std::error_code> readFile(const std::filesystem::path& file);

[[nodiscard]] std::expected<void, std::error_code> replaceFile(const std::filesystem::path& file,
                                                               std::string_view text);

}  // namespace arcaneum::adapters
