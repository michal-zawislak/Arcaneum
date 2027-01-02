export module arcaneum.domain:marks;

import std;

export namespace arcaneum::domain {

enum class Mark : std::uint8_t {
    Clue,
    Revelation,
    Found,
};

class Marks {
public:
    [[nodiscard]] constexpr bool has(Mark mark) const noexcept { return on_[std::to_underlying(mark)]; }

    [[nodiscard]] constexpr Marks with(Mark mark, bool on) const noexcept {
        auto changed = *this;
        changed.on_[std::to_underlying(mark)] = on;
        return changed;
    }

private:
    std::bitset<3> on_;
};

}  // namespace arcaneum::domain
