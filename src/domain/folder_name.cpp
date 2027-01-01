module arcaneum.domain;

import std;

namespace arcaneum::domain {

namespace {

constexpr std::size_t kMaxCharacters = 80;
constexpr std::size_t kMaxBytes = 255;

constexpr std::string_view kNameIfNothingStays = "Arcanum";

constexpr std::array<std::string_view, 22> kReservedOnWindows{
    "CON",  "PRN",  "AUX",  "NUL",  "COM1", "COM2", "COM3", "COM4", "COM5", "COM6", "COM7",
    "COM8", "COM9", "LPT1", "LPT2", "LPT3", "LPT4", "LPT5", "LPT6", "LPT7", "LPT8", "LPT9",
};

constexpr bool isContinuationByte(char byte) {
    return (static_cast<unsigned char>(byte) & 0xC0U) == 0x80U;
}

auto charactersOf(std::string_view text) {
    return text | std::views::chunk_by([](char, char next) { return isContinuationByte(next); });
}

// UTF-8 bytes sort in the same order as the code points: RFC 3629, section 1
constexpr bool isControl(std::string_view character) {
    return character <= "\x1F" || (character >= "\x7F" && character <= "\u009F");
}

constexpr bool isForbidden(std::string_view character) {
    return isControl(character) || std::string_view{R"(<>:"/\|?*)"}.contains(character);
}

std::string withSpacesForForbiddenCharacters(std::string_view text) {
    return charactersOf(text) | std::views::transform([](auto bytes) {
               const std::string_view character{bytes};
               return isForbidden(character) ? std::string_view{" "} : character;
           }) |
           std::views::join | std::ranges::to<std::string>();
}

std::string withSingleSpaces(std::string_view text) {
    return text | std::views::split(' ') | std::views::filter([](auto word) { return !word.empty(); }) |
           std::views::join_with(' ') | std::ranges::to<std::string>();
}

constexpr std::string_view withoutPointsAndSpacesAtTheEnd(std::string_view name) {
    return name.substr(0, name.find_last_not_of(". ") + 1);
}

constexpr char toUpperAscii(char letter) {
    return letter >= 'a' && letter <= 'z' ? static_cast<char>(letter - 'a' + 'A') : letter;
}

constexpr bool isReservedOnWindows(std::string_view name) {
    return std::ranges::any_of(kReservedOnWindows, [name](std::string_view reserved) {
        return std::ranges::equal(name, reserved, {}, toUpperAscii);
    });
}

std::string withHyphenAfterReservedName(std::string name) {
    const auto beforeFirstPoint = withoutPointsAndSpacesAtTheEnd(std::string_view{name}.substr(0, name.find('.')));
    if (isReservedOnWindows(beforeFirstPoint)) {
        name.insert(beforeFirstPoint.size(), 1, '-');
    }
    return name;
}

std::string_view cutToLimits(std::string_view name) {
    std::size_t bytes = 0;
    for (const auto character : charactersOf(name) | std::views::take(kMaxCharacters)) {
        const auto bytesWithCharacter = bytes + character.size();
        if (bytesWithCharacter > kMaxBytes) {
            break;
        }
        bytes = bytesWithCharacter;
    }
    return name.substr(0, bytes);
}

}  // namespace

FolderName FolderName::forTitle(const Title& title) {
    const auto words = withSingleSpaces(withSpacesForForbiddenCharacters(title.text()));
    const auto permitted = withHyphenAfterReservedName(words);
    const auto name = withoutPointsAndSpacesAtTheEnd(cutToLimits(permitted));
    return FolderName{std::string{name.empty() ? kNameIfNothingStays : name}};
}

FolderName::FolderName(std::string text) noexcept : text_{std::move(text)} {}

}  // namespace arcaneum::domain
