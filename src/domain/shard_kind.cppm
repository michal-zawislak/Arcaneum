export module arcaneum.domain:shard_kind;

import std;
import :marks;

export namespace arcaneum::domain {

enum class ShardKind : std::uint8_t {
    Shard,
    Clue,
    Revelation,
    Container,
};

[[nodiscard]] constexpr ShardKind kindOf(Marks marks, bool isContainer) noexcept {
    if (isContainer) {
        return ShardKind::Container;
    }
    if (marks.has(Mark::Revelation)) {
        return ShardKind::Revelation;
    }
    if (marks.has(Mark::Clue)) {
        return ShardKind::Clue;
    }
    return ShardKind::Shard;
}

}  // namespace arcaneum::domain
