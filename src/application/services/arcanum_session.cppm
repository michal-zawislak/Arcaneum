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
        if (opened_) {
            endBecauseOfBug("ArcanumSession was opened while an arcanum is already open");
        }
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
            endBecauseOfBug("ArcanumSession was read while no arcanum is open");
        }
        return *opened_;
    }

    [[noreturn]] static void endBecauseOfBug(std::string_view bug) {
        std::println(std::cerr, "Bug: {}", bug);
        std::terminate();
    }

    std::optional<Opened> opened_;
};

}  // namespace arcaneum::application
