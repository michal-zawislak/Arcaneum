module;

#include <glaze/glaze.hpp>

module arcaneum.adapters.storage;

import std;
import arcaneum.adapters.storage.files;
import arcaneum.application.ports;
import arcaneum.domain;

namespace arcaneum::adapters {

using application::ArcanumCreateError;
using application::ArcanumLoadError;

constexpr std::string_view kFileName = "arcanum.json";
constexpr int kSchemaVersion = 1;

// The app cannot keep an entry yet, so a file that has one must not open.
using NoEntries = std::array<int, 0>;

// glaze cannot read the field names of a struct without linkage.
// NOLINTBEGIN(misc-use-internal-linkage)
struct SchemaVersion {
    int schemaVersion = 0;
};

struct ArcanumFile {
    int schemaVersion = kSchemaVersion;
    std::string name;
    NoEntries sigils{};
    NoEntries seeds{};
};
// NOLINTEND(misc-use-internal-linkage)

namespace {

// NOLINTBEGIN(readability-identifier-naming)
struct StrictOptions : glz::opts {
    bool validate_trailing_whitespace = true;
};

struct WriteOptions : glz::opts {
    std::uint8_t indentation_width = 2;
    bool escape_control_characters = true;
};
// NOLINTEND(readability-identifier-naming)

constexpr glz::opts kUnknownFieldsPermitted{.error_on_unknown_keys = false, .error_on_missing_keys = true};
constexpr StrictOptions kStrict{{.error_on_missing_keys = true}};
constexpr WriteOptions kPretty{{.prettify = true}};

std::expected<std::string, ArcanumCreateError> textFrom(const domain::Arcanum& arcanum) {
    auto text = glz::write<kPretty>(ArcanumFile{.name = arcanum.name().text()});
    if (!text) {
        return std::unexpected{ArcanumCreateError::WriteFailed};
    }
    return *text + '\n';
}

std::expected<domain::Arcanum, ArcanumLoadError> arcanumFrom(const std::string& text) {
    SchemaVersion version;
    if (glz::read<kUnknownFieldsPermitted>(version, text)) {
        return std::unexpected{ArcanumLoadError::ArcanumDamaged};
    }
    if (version.schemaVersion > kSchemaVersion) {
        return std::unexpected{ArcanumLoadError::ArcanumNewer};
    }

    ArcanumFile file;
    if (version.schemaVersion < kSchemaVersion || glz::read<kStrict>(file, text)) {
        return std::unexpected{ArcanumLoadError::ArcanumDamaged};
    }
    return domain::Title::from(file.name)
        .transform([](domain::Title name) { return domain::Arcanum{std::move(name)}; })
        .transform_error([](domain::TitleError) { return ArcanumLoadError::ArcanumDamaged; });
}

ArcanumCreateError createErrorFrom(const std::error_code& error) {
    if (error == std::errc::no_space_on_device) {
        return ArcanumCreateError::DiskFull;
    }
    if (error == std::errc::permission_denied || error == std::errc::operation_not_permitted ||
        error == std::errc::read_only_file_system) {
        return ArcanumCreateError::NotWritable;
    }
    return ArcanumCreateError::WriteFailed;
}

ArcanumLoadError loadErrorFrom(const std::error_code& error, const std::filesystem::path& folder) {
    if (error != std::errc::no_such_file_or_directory && error != std::errc::not_a_directory) {
        return ArcanumLoadError::NotReadable;
    }
    std::error_code ignored;
    return std::filesystem::is_directory(folder, ignored) ? ArcanumLoadError::NoArcanum
                                                          : ArcanumLoadError::FolderMissing;
}

}  // namespace

std::expected<void, ArcanumCreateError> JsonArcanumStore::create(const std::filesystem::path& folder,
                                                                 const domain::Arcanum& arcanum) {
    const auto file = folder / kFileName;
    std::error_code error;
    if (std::filesystem::exists(file, error)) {
        return std::unexpected{ArcanumCreateError::AlreadyAnArcanum};
    }
    if (!error) {
        std::filesystem::create_directories(folder, error);
    }
    if (error) {
        return std::unexpected{createErrorFrom(error)};
    }
    return textFrom(arcanum).and_then(
        [&file](const std::string& text) { return replaceFile(file, text).transform_error(createErrorFrom); });
}

std::expected<domain::Arcanum, ArcanumLoadError> JsonArcanumStore::load(const std::filesystem::path& folder) const {
    return readFile(folder / kFileName)
        .transform_error([&folder](const std::error_code& error) { return loadErrorFrom(error, folder); })
        .and_then(arcanumFrom);
}

}  // namespace arcaneum::adapters
