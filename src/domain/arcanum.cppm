export module arcaneum.domain:arcanum;

import std;
import :title;

export namespace arcaneum::domain {

class Arcanum {
public:
    explicit Arcanum(Title name) noexcept : name_{std::move(name)} {}

    [[nodiscard]] const Title& name() const noexcept { return name_; }

    friend bool operator==(const Arcanum&, const Arcanum&) = default;

private:
    Title name_;
};

}  // namespace arcaneum::domain
