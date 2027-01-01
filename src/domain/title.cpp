module arcaneum.domain;

import std;

namespace arcaneum::domain {

namespace {

constexpr std::size_t kMaxLength = 200;

struct Character {
    char32_t codePoint;
    std::string_view bytes;
};

struct ByteSequence {
    std::size_t length;
    char32_t leadBits;
    char32_t smallestCodePoint;
};

constexpr std::optional<ByteSequence> sequenceAfter(unsigned char lead) {
    if (lead < 0x80U) {
        return ByteSequence{.length = 1, .leadBits = lead, .smallestCodePoint = 0};
    }
    if ((lead & 0xE0U) == 0xC0U) {
        return ByteSequence{.length = 2, .leadBits = lead & 0x1FU, .smallestCodePoint = 0x80};
    }
    if ((lead & 0xF0U) == 0xE0U) {
        return ByteSequence{.length = 3, .leadBits = lead & 0x0FU, .smallestCodePoint = 0x800};
    }
    if ((lead & 0xF8U) == 0xF0U) {
        return ByteSequence{.length = 4, .leadBits = lead & 0x07U, .smallestCodePoint = 0x10000};
    }
    return std::nullopt;
}

constexpr bool isUnicodeScalar(char32_t codePoint) {
    const bool surrogate = codePoint >= 0xD800 && codePoint <= 0xDFFF;
    return codePoint <= 0x10FFFF && !surrogate;
}

// UTF-8 as in RFC 3629, section 3
constexpr std::optional<Character> firstCharacter(std::string_view text) {
    const auto sequence = sequenceAfter(static_cast<unsigned char>(text.front()));
    if (!sequence || text.size() < sequence->length) {
        return std::nullopt;
    }

    const auto bytes = text.substr(0, sequence->length);
    auto codePoint = sequence->leadBits;
    for (const char next : bytes.substr(1)) {
        const auto byte = static_cast<unsigned char>(next);
        if ((byte & 0xC0U) != 0x80U) {
            return std::nullopt;
        }
        codePoint = (codePoint << 6U) | (byte & 0x3FU);
    }

    if (codePoint < sequence->smallestCodePoint || !isUnicodeScalar(codePoint)) {
        return std::nullopt;
    }
    return Character{.codePoint = codePoint, .bytes = bytes};
}

// The property White_Space of the Unicode Character Database, PropList.txt
constexpr bool isWhiteSpace(char32_t codePoint) {
    return (codePoint >= 0x09 && codePoint <= 0x0D) || codePoint == 0x20 || codePoint == 0x85 || codePoint == 0xA0 ||
           codePoint == 0x1680 || (codePoint >= 0x2000 && codePoint <= 0x200A) || codePoint == 0x2028 ||
           codePoint == 0x2029 || codePoint == 0x202F || codePoint == 0x205F || codePoint == 0x3000;
}

}  // namespace

std::expected<Title, TitleError> Title::from(std::string_view text) {
    std::string line;
    std::size_t length = 0;
    bool afterWhiteSpace = false;

    while (!text.empty()) {
        const auto character = firstCharacter(text);
        if (!character) {
            return std::unexpected{TitleError::NotUtf8};
        }
        text.remove_prefix(character->bytes.size());

        if (isWhiteSpace(character->codePoint)) {
            afterWhiteSpace = true;
            continue;
        }
        if (afterWhiteSpace && !line.empty()) {
            line += ' ';
            ++length;
        }
        line += character->bytes;
        ++length;
        afterWhiteSpace = false;
    }

    if (line.empty()) {
        return std::unexpected{TitleError::TitleEmpty};
    }
    if (length > kMaxLength) {
        return std::unexpected{TitleError::TitleTooLong};
    }
    return Title{std::move(line)};
}

Title::Title(std::string text) noexcept : text_{std::move(text)} {}

}  // namespace arcaneum::domain
