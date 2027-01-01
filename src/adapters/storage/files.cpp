module arcaneum.adapters.storage.files;

import std;

namespace arcaneum::adapters {

namespace {

std::error_code writeFile(const std::filesystem::path& file, std::string_view text) {
    std::ofstream stream{file, std::ios::binary};
    stream << text;
    stream.close();
    return stream ? std::error_code{} : std::make_error_code(std::errc::io_error);
}

}  // namespace

std::expected<std::string, std::error_code> readFile(const std::filesystem::path& file) {
    std::error_code error;
    const auto size = std::filesystem::file_size(file, error);
    if (error) {
        return std::unexpected{error};
    }

    std::string text(size, '\0');
    std::ifstream stream{file, std::ios::binary};
    if (!stream.read(text.data(), static_cast<std::streamsize>(text.size()))) {
        return std::unexpected{std::make_error_code(std::errc::io_error)};
    }
    return text;
}

std::expected<void, std::error_code> replaceFile(const std::filesystem::path& file, std::string_view text) {
    auto temporary = file;
    temporary += ".tmp";
    std::error_code ignored;
    std::filesystem::remove(temporary, ignored);

    auto error = writeFile(temporary, text);
    if (!error) {
        std::filesystem::rename(temporary, file, error);
    }
    if (error) {
        std::filesystem::remove(temporary, ignored);
        return std::unexpected{error};
    }
    return {};
}

}  // namespace arcaneum::adapters
