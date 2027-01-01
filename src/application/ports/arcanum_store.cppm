export module arcaneum.application.ports:arcanum_store;

import std;
import arcaneum.domain;

export namespace arcaneum::application {

enum class ArcanumCreateError : std::uint8_t {
    AlreadyAnArcanum,
    NotWritable,
    DiskFull,
    WriteFailed,
};

enum class ArcanumLoadError : std::uint8_t {
    FolderMissing,
    NoArcanum,
    ArcanumDamaged,
    ArcanumNewer,
    NotReadable,
};

class ArcanumStore {
public:
    ArcanumStore() = default;
    ArcanumStore(const ArcanumStore&) = delete;
    ArcanumStore& operator=(const ArcanumStore&) = delete;
    virtual ~ArcanumStore() = default;

    [[nodiscard]] virtual std::expected<void, ArcanumCreateError> create(const std::filesystem::path& folder,
                                                                         const domain::Arcanum& arcanum) = 0;
    [[nodiscard]] virtual std::expected<domain::Arcanum, ArcanumLoadError> load(
        const std::filesystem::path& folder) const = 0;
};

}  // namespace arcaneum::application
