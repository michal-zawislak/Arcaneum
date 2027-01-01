export module arcaneum.application:arcanum_session;

import std;
import arcaneum.domain;

export namespace arcaneum::application {

class ArcanumSession {
public:
    ArcanumSession() = default;
    ArcanumSession(const ArcanumSession&) = delete;
    ArcanumSession& operator=(const ArcanumSession&) = delete;
    ~ArcanumSession() = default;

    void open(std::filesystem::path folder, domain::Arcanum arcanum) {
        opened_.emplace(std::move(folder), std::move(arcanum));
    }
    void close() noexcept { opened_.reset(); }

    [[nodiscard]] bool isOpen() const noexcept { return opened_.has_value(); }
    [[nodiscard]] const std::filesystem::path& folder() const { return opened().folder; }
    [[nodiscard]] const domain::Arcanum& arcanum() const { return opened().arcanum; }

private:
    struct Opened {
        std::filesystem::path folder;
        domain::Arcanum arcanum;
    };

    [[nodiscard]] const Opened& opened() const {
        if (!opened_) {
            std::println(std::cerr, "Bug: ArcanumSession was read while no arcanum is open");
            std::terminate();
        }
        return *opened_;
    }

    std::optional<Opened> opened_;
};

}  // namespace arcaneum::application
