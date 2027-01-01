export module arcaneum.domain:title;

import std;

export namespace arcaneum::domain {

enum class TitleError : std::uint8_t {
    TitleEmpty,
    TitleTooLong,
    NotUtf8,
};

class Title {
public:
    [[nodiscard]] static std::expected<Title, TitleError> from(std::string_view text);

    [[nodiscard]] const std::string& text() const noexcept { return text_; }

    friend bool operator==(const Title&, const Title&) = default;

private:
    explicit Title(std::string text) noexcept;

    std::string text_;
};

}  // namespace arcaneum::domain
